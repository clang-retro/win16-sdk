#!/bin/sh
# Build the 16-bit Windows (i8086-pc-win16) libraries into a DOS sysroot,
# after clang-retro/dos-sdk's scripts/build-sysroot.sh has built the DOS ones
# (it runs this script when WIN16_SDK names this checkout):
#   $SYSROOT/include/windows.h, windowsx.h, commdlg.h, mmsystem.h ...
#                                           Windows API declarations
#   $SYSROOT/share/licenses/win16-sdk/      their licence (Apache-2.0 WITH LLVM-exception) and NOTICE
#   $SYSROOT/lib/win16/windows.lnk          imports of the Windows API
#   $SYSROOT/lib/win16/windows300.lnk       ... for Windows 3.0 programs
#   $SYSROOT/lib/win16/windows200.lnk       ... for Windows 2.x
#   $SYSROOT/lib/win16/windows100.lnk       ... for Windows 1.x
#   $SYSROOT/lib/win16/dibeng.lnk           imports of the DIB engine
#                                           (Windows 95 display drivers)
#   $SYSROOT/lib/win16/libw.lib             the Windows Profiler functions
#   $SYSROOT/lib/win16/ver.lib              GetWindowsDir, GetSystemDir
#   $SYSROOT/lib/win16/<model>/scrnsave.lib the screen saver library
#   $SYSROOT/lib/win16/<model>/crt0.obj     program startup code
#   $SYSROOT/lib/win16/<model>/libentry.obj DLL startup code
#   $SYSROOT/lib/win16/<model>/quickwin.obj console window of a program
#                                           with main() (clang -mquickwin)
#   $SYSROOT/lib/win16/<model>/libc.a       C library with the Windows layer
#   $SYSROOT/lib/win16/<model>/libclang_rt.builtins.a, libc++.a, libc++abi.a
#   $SYSROOT/lib/win16/<model>/dll/         the libraries again for DLLs in
#                                           the small and medium models,
#                                           built with -mwindows-dll
# picolibc's DOS layer serves Windows too: Windows programs call DOS for
# files and the clock. The builtins and libc++ are built again, as Windows
# returns structures through far pointers in every model.
#   LLVM_SRC, PICOLIBC_SRC, BIN, SYSROOT, WORK as for dos-sdk's
#                 scripts/build-sysroot.sh
#   DOS_SDK       clang-retro/dos-sdk checkout, for its builtins and libc++
#                 scripts (default: ../dos-sdk next to this checkout)
#   WIN16_MODELS  memory models (default: small medium compact large; the
#                 huge models and tiny do not exist on Windows)
#   NO_CXX        set to skip libc++
set -e
: "${LLVM_SRC:?set LLVM_SRC}" "${PICOLIBC_SRC:?set PICOLIBC_SRC}" "${BIN:?set BIN}" "${SYSROOT:?set SYSROOT}"
WORK=${WORK:-$PWD/build}
here=$(cd "$(dirname "$0")" && pwd)
DOS_SDK=${DOS_SDK:-$here/../dos-sdk}
[ -f "$DOS_SDK/scripts/build-builtins.sh" ] ||
  { echo "set DOS_SDK to a clang-retro/dos-sdk checkout" >&2; exit 1; }
mkdir -p "$WORK" "$SYSROOT/lib/win16"
PATH=$BIN:$PATH
export PATH
cp "$here/lib/windows.lnk" "$here/lib/windows300.lnk" \
  "$here/lib/windows100.lnk" "$here/lib/dibeng.lnk" \
  "$here/lib/windows200.lnk" "$SYSROOT/lib/win16/"
mkdir -p "$SYSROOT/include"
cp "$here"/include/*.h "$SYSROOT/include/"
# The stubs of the Visual Basic API functions (vbapi.h). They have no
# relocations, so one library serves every memory model.
"$BIN/clang" --target=i8086-pc-win16 -c "$here/vbapi/vbapi.S" -o "$WORK/vbapi.obj"
rm -f "$SYSROOT/lib/win16/vbapi.lib"
"$BIN/llvm-ar" rcs "$SYSROOT/lib/win16/vbapi.lib" "$WORK/vbapi.obj"
# The code parts of the SDK's LIBW.LIB and VER.LIB. Their functions are
# far and use far pointers only, so one library serves every model.
for l in libw:profile ver:verdir; do
  "$BIN/clang" --target=i8086-pc-win16 -ffreestanding -Os -Wall \
    -I"$here/include" -c "$here/libw/${l#*:}.c" -o "$WORK/${l#*:}.obj"
  rm -f "$SYSROOT/lib/win16/${l%%:*}.lib"
  "$BIN/llvm-ar" rcs "$SYSROOT/lib/win16/${l%%:*}.lib" "$WORK/${l#*:}.obj"
done
mkdir -p "$SYSROOT/share/licenses/win16-sdk"
cp "$here/LICENSE" "$SYSROOT/share/licenses/win16-sdk/LICENSE"
cp "$here/NOTICE.md" "$SYSROOT/share/licenses/win16-sdk/README.md"
for m in ${WIN16_MODELS:-small medium compact large}; do
variants=normal
case $m in small|medium) variants="normal dll" ;; esac
for v in $variants; do
  cross="$PICOLIBC_SRC/scripts/cross-clang-i8086-win16-$m.txt"
  if [ $v = dll ]; then
    b="$WORK/picolibc-win16-dll-$m" i="$WORK/picolibc-install-win16-dll-$m"
    d="$SYSROOT/lib/win16/$m/dll"
    # The cross file with -mwindows-dll added to the compiler.
    sed "s|'-nostdlib'\]|'-nostdlib', '-mwindows-dll']|; s|@DIRNAME@|$PICOLIBC_SRC/scripts|" \
      "$cross" >"$WORK/cross-win16-dll-$m.txt"
    cross="$WORK/cross-win16-dll-$m.txt"
  else
    b="$WORK/picolibc-win16-$m" i="$WORK/picolibc-install-win16-$m"
    d="$SYSROOT/lib/win16/$m"
  fi
  rm -rf "$b" "$i"
  meson setup "$b" "$PICOLIBC_SRC" \
    --cross-file "$cross" \
    -Dos-msdos=true -Dmultilib=false -Dpicocrt=false -Dsemihost=false \
    -Dtests=false -Dposix-console=true -Dsingle-thread=true \
    -Dthread-local-storage=false -Dspecsdir=none \
    --prefix="$i" >"$b.log" 2>&1 || { tail -20 "$b.log"; exit 1; }
  ninja -C "$b" install >>"$b.log" 2>&1 ||
    { grep -E 'error|FAILED' "$b.log" | head -20; exit 1; }
  mkdir -p "$d"
  if [ $v = dll ]; then
    cp "$i/lib/libc.a" "$d/"
  else
    cp "$i/lib/crt0.obj" "$i/lib/libentry.obj" "$i/lib/libc.a" "$d/"
    # The QuickWin console window, which -mquickwin links after crt0.obj.
    "$BIN/clang" --target=i8086-pc-win16 -mcmodel=$m --sysroot="$SYSROOT" \
      -Os -Wall -c "$here/quickwin/quickwin.c" -o "$d/quickwin.obj"
    # The screen saver library (scrnsave.h), which has WinMain.
    "$BIN/clang" --target=i8086-pc-win16 -mcmodel=$m --sysroot="$SYSROOT" \
      -Os -Wall -c "$here/scrnsave/scrnsave.c" -o "$WORK/scrnsave-$m.obj"
    rm -f "$d/scrnsave.lib"
    "$BIN/llvm-ar" rcs "$d/scrnsave.lib" "$WORK/scrnsave-$m.obj"
  fi
done
done
models=${WIN16_MODELS:-small medium compact large}
OS=win16 MODELS=$models sh "$DOS_SDK/scripts/build-builtins.sh"
[ -n "$NO_CXX" ] || OS=win16 MODELS=$models sh "$DOS_SDK/scripts/build-libcxx.sh"
echo "Windows libraries installed in $SYSROOT/lib/win16"
