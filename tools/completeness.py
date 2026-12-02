#!/usr/bin/env python3
"""Measure how complete the SDK is against the Windows 3.1 SDK.

    completeness.py --ref "<Windows 3.1 SDK>/sdk" [--markdown]

The reference is the C part of the Microsoft Windows 3.1 SDK: the .H
files in sdk/INCLUDE and the import libraries in sdk/LIB. This script
reads them only to count names. It does not copy them, and the
repository does not contain them.

It measures five areas:

 * Headers: each reference .H file that include/ has (same name, any
   case).
 * Functions: each function that the reference headers declare, that our
   headers declare as a function or define as a macro.
 * Types: each typedef name of the reference headers, that our headers
   define with typedef or as a macro.
 * Constants and macros: each #define name of the reference headers (not
   the empty guard macros), that our headers define (as a macro, a
   function or a typedef).
 * Imports: each entry of the import libraries (module and ordinal, or
   module and name), that lib/windows.lnk has. WEP and DriverProc are
   not counted, because each DLL exports its own WEP and each installable
   driver exports its own DriverProc.

The completeness is the mean of the five percentages. The script uses
the same text scanner for the reference and for our headers, so that the
two counts agree.
"""
import argparse
import glob
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

# Words that come before "(" in a declaration but are not function names.
NOT_NAMES = {
    "void", "int", "char", "long", "short", "unsigned", "signed", "float",
    "double", "const", "volatile", "struct", "union", "enum", "sizeof",
    "return", "if", "while", "for", "switch", "far", "near", "pascal",
    "cdecl", "_far", "_near", "_pascal", "_cdecl", "__far", "__near",
    "__pascal", "__cdecl", "_export", "__export", "_loadds", "__loadds",
    "_huge", "__huge", "huge", "interrupt", "_interrupt", "__attribute__",
    "__declspec", "defined", "extern", "static", "inline", "__inline",
}


def strip_comments(text):
    """Remove C block comments and line comments from TEXT."""
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", " ", text)


def join_lines(text):
    """Join the lines that end with a backslash to the next line."""
    return re.sub(r"\\\r?\n", " ", text)


def split_code(text):
    """Split TEXT into preprocessor lines and C code.

    The lines in an "#ifdef __cplusplus" block are dropped, because they
    hold only the extern "C" braces. Returns (directives, code).
    """
    directives, code = [], []
    skip = 0
    depth = 0
    for line in text.splitlines():
        s = line.strip()
        if s.startswith("#"):
            d = re.sub(r"^#\s*", "", s)
            if skip:
                if re.match(r"if", d):
                    depth += 1
                elif re.match(r"endif", d):
                    if depth == 0:
                        skip = 0
                    else:
                        depth -= 1
                elif re.match(r"(else|elif)", d) and depth == 0:
                    skip = 0
                continue
            if re.match(r"(ifdef\s+__cplusplus|if\s+defined\s*\(?\s*__cplusplus)",
                        d):
                skip, depth = 1, 0
                continue
            directives.append(d)
            continue
        if not skip:
            code.append(line)
    return directives, "\n".join(code)


def collapse_braces(code):
    """Replace each {...} block in CODE with "{}", innermost first."""
    code = re.sub(r'extern\s*"C"\s*\{', " ", code)
    prev = None
    while prev != code:
        prev = code
        code = re.sub(r"\{[^{}]*\}", "{}", code)
    # A function body ends a statement, as a ";" does.
    return re.sub(r"\)\s*\{\}", ");", code)


def typedef_names(stmt):
    """Return the names that the typedef statement STMT defines."""
    stmt = re.sub(r"\{\}", " ", stmt)
    names = set()
    # Function pointer types: typedef int (FAR PASCAL *NAME)(...).
    for m in re.finditer(r"\(\s*[\w\s]*\*\s*(\w+)\s*\)\s*\(", stmt):
        names.add(m.group(1))
    if names:
        return names
    # Function types: typedef int FAR PASCAL NAME(...).
    m = re.match(r"typedef\b[^(]*?\b(\w+)\s*\(", stmt)
    if m and m.group(1) not in NOT_NAMES:
        return {m.group(1)}
    body = re.sub(r"^\s*typedef\b", "", stmt)
    body = re.sub(r"\[[^\]]*\]", "", body)
    for part in body.split(","):
        ids = re.findall(r"[A-Za-z_]\w*", part)
        if ids:
            names.add(ids[-1])
    return names


def scan_header(path):
    """Scan one header file.

    Returns a dict with the sets "functions", "types" and "macros".
    """
    with open(path, encoding="latin-1") as f:
        text = f.read()
    text = join_lines(strip_comments(text))
    directives, code = split_code(text)
    macros = set()
    for d in directives:
        m = re.match(r"define\s+([A-Za-z_]\w*)(\(?)(.*)", d)
        if not m:
            continue
        name, paren, value = m.groups()
        if not paren and not value.strip():
            continue                # an empty guard or switch macro
        macros.add(name)
    functions, types = set(), set()
    code = collapse_braces(code)
    for stmt in code.split(";"):
        stmt = " ".join(stmt.split())
        if not stmt:
            continue
        m = re.match(r"DECLARE_HANDLE(?:32)?\s*\(\s*(\w+)\s*\)$", stmt)
        if m:
            types.add(m.group(1))
            continue
        if re.match(r"typedef\b", stmt):
            types |= typedef_names(stmt)
            continue
        m = re.match(r"(?:extern\s+)?[\w\s\*]*?\b([A-Za-z_]\w*)\s*\(", stmt)
        if not m:
            continue
        name = m.group(1)
        head = stmt[:m.start(1)].strip()
        if (name in NOT_NAMES or not head or "=" in head
                or not re.search(r"[a-z]", name)):
            continue
        functions.add(name)
    return {"functions": functions, "types": types, "macros": macros}


def scan_dir(directory, pattern):
    """Scan each header in DIRECTORY that matches the glob PATTERN.

    Returns {header name (lower case): scan result}.
    """
    result = {}
    for path in sorted(glob.glob(os.path.join(directory, pattern))):
        if os.path.isfile(path):
            result[os.path.basename(path).lower()] = scan_header(path)
    return result


def omf_imports(path):
    """Return the import definitions of the OMF library at PATH.

    Each is (module, ordinal or None, name), from the IMPDEF records
    (COMENT class 0xA0, subtype 1).
    """
    with open(path, "rb") as f:
        data = f.read()
    out = []
    pos = 0
    while pos + 3 <= len(data):
        rtype = data[pos]
        rlen = struct.unpack_from("<H", data, pos + 1)[0]
        body = data[pos + 3:pos + 3 + rlen]
        if rtype == 0xF0:           # library header: skip to the first page
            pos += rlen + 3
            continue
        if rtype == 0xF1:           # library end
            break
        if rtype == 0x88 and len(body) > 3 and body[1] == 0xA0 \
                and body[2] == 0x01:
            by_ord = body[3]
            i = 4
            n = body[i]
            internal = body[i + 1:i + 1 + n].decode("latin-1")
            i += 1 + n
            n = body[i]
            module = body[i + 1:i + 1 + n].decode("latin-1")
            i += 1 + n
            ordinal = None
            if by_ord:
                ordinal = struct.unpack_from("<H", body, i)[0]
            out.append((module.upper(), ordinal, internal))
        pos += rlen + 3
        if rtype == 0x8A or rtype == 0x8B:
            # Module end: the next module starts at a page boundary. Find
            # the next THEADR (0x80) record.
            nxt = data.find(b"\x80", pos)
            while nxt != -1 and nxt < len(data):
                if nxt + 3 <= len(data):
                    ln = struct.unpack_from("<H", data, nxt + 1)[0]
                    if 0 < ln < 256 and nxt + 3 < len(data) \
                            and data[nxt + 3] == ln - 2:
                        break
                nxt = data.find(b"\x80", nxt + 1)
            if nxt == -1:
                break
            pos = nxt
    return out


def norm_name(name):
    """Return NAME in the form that the import lists compare."""
    return name.lstrip("_").upper()


def our_imports():
    """Return the set of import keys that lib/windows.lnk has.

    A key is (module, "#" ordinal) and (module, name).
    """
    keys = set()
    with open(os.path.join(ROOT, "lib", "windows.lnk")) as f:
        for line in f:
            m = re.match(r"import\s+(\S+)\s+(\w+)\.(\S+)", line)
            if not m:
                continue
            name, module, entry = m.groups()
            module = module.upper()
            keys.add((module, norm_name(name)))
            if entry.isdigit():
                keys.add((module, "#%d" % int(entry)))
            else:
                keys.add((module, norm_name(entry)))
    return keys


def pct(have, total):
    """Return HAVE / TOTAL as a percentage, or 100 when TOTAL is 0."""
    return 100.0 * have / total if total else 100.0


def show(value):
    """Return the percentage VALUE as text, rounded down to 0.1, so that
    the text shows 100% only when nothing is missing."""
    return "%.1f%%" % (math.floor(value * 10) / 10)


def measure(ref):
    """Measure the SDK against the reference SDK directory REF.

    Returns (areas, per_header, missing). AREAS is a list of
    (name, have, total). PER_HEADER is a list of
    (header, have functions, total functions). MISSING maps an area name
    to the sorted names that we do not have.
    """
    ref_inc = scan_dir(os.path.join(ref, "INCLUDE"), "*.[Hh]")
    ours = scan_dir(os.path.join(ROOT, "include"), "*.h")
    our_funcs = set().union(*(h["functions"] for h in ours.values()))
    our_types = set().union(*(h["types"] for h in ours.values()))
    our_macros = set().union(*(h["macros"] for h in ours.values()))

    areas, missing, per_header = [], {}, []

    have = [h for h in ref_inc if h in ours]
    areas.append(("Headers", len(have), len(ref_inc)))
    missing["Headers"] = sorted(h for h in ref_inc if h not in ours)

    ref_funcs, ref_types, ref_macros = set(), set(), set()
    for name, h in ref_inc.items():
        ref_funcs |= h["functions"]
        ref_types |= h["types"]
        ref_macros |= h["macros"]
        got = h["functions"] & (our_funcs | our_macros)
        if h["functions"]:
            per_header.append((name, len(got), len(h["functions"])))
    # A name that the reference declares as a function is not counted
    # again as a macro.
    ref_macros -= ref_funcs

    for area, ref_set, our_set in (
            ("Functions", ref_funcs, our_funcs | our_macros),
            ("Types", ref_types, our_types | our_macros),
            ("Constants and macros", ref_macros,
             our_macros | our_funcs | our_types)):
        got = ref_set & our_set
        areas.append((area, len(got), len(ref_set)))
        missing[area] = sorted(ref_set - our_set)

    ref_imps = set()
    for lib in sorted(glob.glob(os.path.join(ref, "LIB", "*.[Ll][Ii][Bb]"))):
        for module, ordinal, name in omf_imports(lib):
            # Each DLL exports its own WEP, and each installable driver
            # (MMSYSTEM.DLL and PENWIN.DLL too) exports its own DriverProc.
            # They are entry points, not imports.
            if norm_name(name) in ("WEP", "DRIVERPROC"):
                continue
            ref_imps.add((module, ordinal, norm_name(name)))
    mine = our_imports()
    got, miss = 0, []
    for module, ordinal, name in sorted(ref_imps,
                                        key=lambda x: (x[0], x[2])):
        key = (module, "#%d" % ordinal) if ordinal is not None \
            else (module, name)
        if key in mine:
            got += 1
        else:
            miss.append("%s.%s" % (module, name))
    areas.append(("Imports", got, len(ref_imps)))
    missing["Imports"] = miss
    return areas, per_header, missing


def main():
    """Parse the arguments, measure, and print the result."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--ref", required=True,
                    help="the sdk directory of the Windows 3.1 SDK "
                         "(it has INCLUDE and LIB)")
    ap.add_argument("--markdown", action="store_true",
                    help="print Markdown tables for docs/completeness.md")
    ap.add_argument("--missing", action="store_true",
                    help="also print the names that we do not have")
    args = ap.parse_args()
    areas, per_header, missing = measure(args.ref)
    total = sum(pct(h, t) for _, h, t in areas) / len(areas)
    if args.markdown:
        print("| Area | Have | Reference | Percent |")
        print("| --- | ---: | ---: | ---: |")
        for name, h, t in areas:
            print("| %s | %d | %d | %s |" % (name, h, t, show(pct(h, t))))
        print("| **Completeness** | | | **%s** |" % show(total))
        print()
        print("| Reference header | Functions we have | Functions | Percent |")
        print("| --- | ---: | ---: | ---: |")
        for name, h, t in per_header:
            print("| `%s` | %d | %d | %s |" % (name.upper(), h, t,
                                               show(pct(h, t))))
    else:
        for name, h, t in areas:
            print("%-22s %5d / %5d  %6s" % (name, h, t, show(pct(h, t))))
        print("%-22s %22s" % ("Completeness", show(total)))
    if args.missing:
        for name, names in missing.items():
            print("\n## %s not in the SDK (%d)\n" % (name, len(names)))
            for n in names:
                print(n)
    return 0


if __name__ == "__main__":
    sys.exit(main())
