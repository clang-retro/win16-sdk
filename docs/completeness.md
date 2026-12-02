# Completeness

**Completeness: 100%** of the Windows 3.1 SDK.

This page tells how we measure the completeness of the SDK. It also gives
the result for each area.

## Reference

The reference is the C part of the Microsoft Windows 3.1 SDK (1992):

- The `.H` files in `sdk/INCLUDE` (25 files).
- The import libraries in `sdk/LIB` (`LIBW.LIB`, `COMMDLG.LIB`,
  `DDEML.LIB`, `MMSYSTEM.LIB` and the other DLL libraries).

The MASM `.INC` files are not in the reference, because the SDK is for C
and C++.

The headers of this SDK also have APIs that are not in the Windows 3.1
SDK, for example OLE 2, WinSock, ODBC, Video for Windows and WinG. The
measurement does not count these APIs. Thus, they do not increase the
percentage.

## Method

The script `tools/completeness.py` does the measurement. It reads the
reference files only to count names. It does not copy the files. This
repository does not contain the reference files, and CI does not
download them. Thus, you must have a copy of the Windows 3.1 SDK to do
the measurement again:

```sh
python3 tools/completeness.py --ref "<Windows 3.1 SDK>/sdk" --markdown
python3 tools/completeness.py --ref "<Windows 3.1 SDK>/sdk" --missing
```

The script uses the same text scanner for the reference headers and for
the headers in `include/`. The scanner removes the comments and the
`#ifdef __cplusplus` blocks. Then it finds the names in these areas
(`DECLARE_HANDLE(name)` counts as a `typedef` of `name`):

| Area | A reference item is | We have the item when |
| --- | --- | --- |
| Headers | a `.H` file in `sdk/INCLUDE` | `include/` has a file with the same name (the case is not important) |
| Functions | a function declaration | our headers declare a function, or define a macro, with the same name |
| Types | a `typedef` name | our headers define the name with `typedef` or as a macro |
| Constants and macros | a `#define` name that has a value or parameters | our headers define the name as a macro, a function or a type |
| Imports | an import definition (`IMPDEF`) in a reference `.LIB` file, except `WEP` and `DriverProc` (refer to the note below) | `lib/windows.lnk` has the same module and ordinal (or the same module and name, if the entry has no ordinal) |

The scanner does not look at `#if` conditions. Thus, a name counts if a
header has it for one Windows version or more.

The completeness is the mean of the five area percentages. Each area has
the same weight, so that the large number of constants does not hide
the other areas. The script rounds each percentage down to 0.1. Thus, it
shows 100% only when no item is missing.

## Result

Measured on 2026-12-02.

| Area | Have | Reference | Percent |
| --- | ---: | ---: | ---: |
| Headers | 25 | 25 | 100.0% |
| Functions | 1069 | 1069 | 100.0% |
| Types | 576 | 576 | 100.0% |
| Constants and macros | 4193 | 4193 | 100.0% |
| Imports | 1162 | 1162 | 100.0% |
| **Completeness** | | | **100.0%** |

### Functions for each reference header

The table shows only the reference headers that declare functions.

| Reference header | Functions we have | Functions | Percent |
| --- | ---: | ---: | ---: |
| `COMMDLG.H` | 9 | 9 | 100.0% |
| `DDEML.H` | 27 | 27 | 100.0% |
| `LZEXPAND.H` | 10 | 10 | 100.0% |
| `MMSYSTEM.H` | 117 | 117 | 100.0% |
| `OLE.H` | 66 | 66 | 100.0% |
| `PENWIN.H` | 52 | 52 | 100.0% |
| `PENWOEM.H` | 7 | 7 | 100.0% |
| `PRINT.H` | 15 | 15 | 100.0% |
| `SCRNSAVE.H` | 8 | 8 | 100.0% |
| `SHELLAPI.H` | 14 | 14 | 100.0% |
| `STRESS.H` | 11 | 11 | 100.0% |
| `TOOLHELP.H` | 34 | 34 | 100.0% |
| `VER.H` | 10 | 10 | 100.0% |
| `WINDOWS.H` | 681 | 681 | 100.0% |
| `WINMEM32.H` | 8 | 8 | 100.0% |

## Notes

The imports area does not count `WEP` and `DriverProc`. These are entry
points, not imports. Each DLL exports its own `WEP`, and each installable
driver exports its own `DriverProc`. `PENWIN.LIB` has an import of
`PENWIN.DriverProc`, because `PENWIN.DLL` is an installable driver. A pen
driver that links `PENWIN.LIB` defines its own `DriverProc`. Thus
`lib/windows.lnk` does not import `PENWIN.DriverProc`.

`penwin.h` declares `PenPacket`, because the Windows 3.1 `PENWIN.H`
declares it. No DLL of Windows 3.1 exports `PenPacket`, and no import
library of the Windows 3.1 SDK has it. Thus a call to `PenPacket` does
not link. Do not use this function.

## Static libraries

Some functions of the reference are not in a DLL. The SDK has them in
static libraries: `scrnsave.lib`, `libw.lib` (the Windows Profiler) and
`ver.lib` (`GetWindowsDir`, `GetSystemDir`). Refer to
[Static libraries](libraries.md).

## Update this page

Do the measurement again after a change to `include/` or `lib/`. Then
change the tables on this page and the percentage in `README.md`.
