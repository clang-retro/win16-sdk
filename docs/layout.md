# Repository layout

The repository has these files and directories:

```
include/                   16-bit Windows API headers (see below)
lib/windows.lnk            imports of the Windows 3.1 API
lib/windows300.lnk         ... for Windows 3.0
lib/windows200.lnk         ... for Windows 2.x
lib/windows100.lnk         ... for Windows 1.x
lib/dibeng.lnk             imports of the Windows 95 DIB engine (display drivers)
libw/                      the code parts of LIBW.LIB and VER.LIB (libw.lib, ver.lib)
scrnsave/                  the screen saver library (scrnsave.lib)
build-sysroot.sh           builds <sysroot>/lib/win16 (see below)
cfg/                       --config files for the toolchain package
tools/ne-check.py          checks an NE program for a Windows version
tools/win16-imports.py     import list for a DLL
tools/gen-win16-imports.py makes lib/*.lnk
tools/check-headers.py     checks the headers against Wine and mingw-w64
tools/check-ddk.py         checks gdidefs.h and dibeng.h against your own DDK
tools/completeness.py      measures the SDK against your own Windows 3.1 SDK
tools/make-dist.sh         makes the redistributable SDK archive
NOTICE.md                  what the SDK is made of, and its licences
tests/                     the tests, run in Wine
```

A sysroot that you build with the SDK has these files, next to the DOS
libraries:

```
<sysroot>/include/windows.h, windowsx.h, commdlg.h, ...
<sysroot>/lib/win16/windows*.lnk, dibeng.lnk
<sysroot>/lib/win16/vbapi.lib, libw.lib, ver.lib
<sysroot>/share/licenses/win16-sdk/
<sysroot>/lib/win16/<model>/       crt0.obj, libentry.obj (DLLs), quickwin.obj, scrnsave.lib, libc.a,
                                   libclang_rt.builtins.a, libc++.a, libc++abi.a
<sysroot>/lib/win16/<model>/dll/   the libraries again for DLLs in the
                                   small and medium models (dll/eh: with
                                   C++ exceptions)
```
