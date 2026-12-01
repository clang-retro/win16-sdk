#!/bin/sh
# Make the redistributable Win16 SDK archive from an assembled clang-retro
# package (dos-sdk's packaging/assemble.sh):
#
#   tools/make-dist.sh PACKAGE OUTPUT.tar.xz
#
# The archive unpacks over a clang-retro package, which has the DOS headers
# and libraries that these build on:
#   bin/win*.cfg                    the --config files of the Windows targets
#   i8086-msdos/include/            the Windows headers (include/ here)
#   i8086-msdos/lib/win16/          the import lists, vbapi.lib, libw.lib,
#                                   ver.lib and the libraries of every
#                                   memory model (with scrnsave.lib)
#   share/clang-retro/                ne-check.py, win16-imports.py,
#                                   check-headers.py, docs/win16-README.md,
#                                   docs/win16/*.md
#   share/licenses/win16-sdk/       the licences (see NOTICE.md)
set -e
pkg=${1:?usage: make-dist.sh PACKAGE OUTPUT.tar.xz} out=${2:?}
here=$(cd "$(dirname "$0")/.." && pwd)
lib=$pkg/i8086-msdos/lib/win16
[ -d "$lib" ] || { echo "no $lib: not a clang-retro package" >&2; exit 1; }
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
d=$stage/win16-sdk
mkdir -p "$d/bin" "$d/i8086-msdos/include" "$d/i8086-msdos/lib" \
  "$d/share/clang-retro/docs" "$d/share/licenses/win16-sdk"
cp "$here"/cfg/*.cfg "$d/bin/"
cp "$here"/include/*.h "$d/i8086-msdos/include/"
cp -R "$lib" "$d/i8086-msdos/lib/"
# The import lists and headers of this checkout, over the package's.
cp "$here"/lib/*.lnk "$d/i8086-msdos/lib/win16/"
# The Visual Basic API stubs of this checkout (vbapi.h).
"$pkg/bin/clang" --target=i8086-pc-win16 -c "$here/vbapi/vbapi.S" -o "$stage/vbapi.obj"
rm -f "$d/i8086-msdos/lib/win16/vbapi.lib"
"$pkg/bin/llvm-ar" rcs "$d/i8086-msdos/lib/win16/vbapi.lib" "$stage/vbapi.obj"
# The code parts of LIBW.LIB and VER.LIB, and the screen saver library of
# each memory model, from this checkout.
for l in libw:profile ver:verdir; do
  "$pkg/bin/clang" --target=i8086-pc-win16 -ffreestanding -Os \
    -I"$here/include" -c "$here/libw/${l#*:}.c" -o "$stage/${l#*:}.obj"
  rm -f "$d/i8086-msdos/lib/win16/${l%%:*}.lib"
  "$pkg/bin/llvm-ar" rcs "$d/i8086-msdos/lib/win16/${l%%:*}.lib" \
    "$stage/${l#*:}.obj"
done
for m in small medium compact large; do
  [ -d "$d/i8086-msdos/lib/win16/$m" ] || continue
  "$pkg/bin/clang" --target=i8086-pc-win16 -mcmodel=$m -ffreestanding -Os \
    -I"$here/include" -c "$here/scrnsave/scrnsave.c" -o "$stage/scrnsave.obj"
  rm -f "$d/i8086-msdos/lib/win16/$m/scrnsave.lib"
  "$pkg/bin/llvm-ar" rcs "$d/i8086-msdos/lib/win16/$m/scrnsave.lib" \
    "$stage/scrnsave.obj"
done
cp "$here/tools/ne-check.py" "$here/tools/win16-imports.py" \
  "$here/tools/check-headers.py" "$d/share/clang-retro/"
cp "$here/README.md" "$d/share/clang-retro/docs/win16-README.md"
# The full documentation (README.md is a short summary).
mkdir -p "$d/share/clang-retro/docs/win16"
cp "$here"/docs/*.md "$d/share/clang-retro/docs/win16/"
l=$d/share/licenses/win16-sdk
cp "$here/LICENSE" "$l/LICENSE"
cp "$here/NOTICE.md" "$l/NOTICE.md"
for f in LLVM-LICENSE.TXT COPYING.picolibc; do
  [ -f "$pkg/share/licenses/$f" ] ||
    { echo "no $pkg/share/licenses/$f" >&2; exit 1; }
  cp "$pkg/share/licenses/$f" "$l/"
done
mkdir -p "$(dirname "$out")"
out=$(cd "$(dirname "$out")" && pwd)/$(basename "$out")
tar -C "$d" -cf - . | xz -T0 -9 >"$out"
echo "$out: $(du -h "$out" | cut -f1)"
