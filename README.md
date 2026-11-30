# win16-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Win16](https://clang-retro.github.io/assets/brand/badges/win16.svg)](https://clang-retro.github.io/win16-sdk/)

The 16-bit Windows (Windows 1.x to 3.x) part of the clang-retro SDK, for
`clang --target=i8086-pc-win16` from [clang-retro/llvm](https://github.com/clang-retro/llvm):
the Windows 3.1 SDK headers (`<windows.h>` and the rest, written for
clang-retro under the AGPL-3.0-only licence), the import lists of the Windows API, the scripts that build
the Windows libraries into a DOS sysroot, the config files, the checkers
and the tests. It was split out of
[clang-retro/dos-sdk](https://github.com/clang-retro/dos-sdk), which still
builds the DOS sysroot these libraries go into and the toolchain packages.

```
include/                   16-bit Windows API headers (see below)
lib/windows.lnk            imports of the Windows 3.1 API
lib/windows300.lnk         ... for Windows 3.0
lib/windows200.lnk         ... for Windows 2.x
lib/windows100.lnk         ... for Windows 1.x
lib/dibeng.lnk             imports of the Windows 95 DIB engine (display drivers)
build-sysroot.sh           builds <sysroot>/lib/win16 (see below)
cfg/                       --config files for the toolchain package
tools/ne-check.py          checks an NE program for a Windows version
tools/win16-imports.py     import list for a DLL
tools/gen-win16-imports.py makes lib/*.lnk
tools/check-headers.py     checks the headers against Wine and mingw-w64
tools/check-ddk.py         checks gdidefs.h and dibeng.h against your own DDK
tools/make-dist.sh         makes the redistributable SDK archive
NOTICE.md                  what the SDK is made of, and its licences
tests/                     the tests, run in Wine
```

A sysroot built with it holds, next to the DOS libraries:

```
<sysroot>/include/windows.h, windowsx.h, commdlg.h, ...
<sysroot>/lib/win16/windows*.lnk, dibeng.lnk
<sysroot>/share/licenses/win16-sdk/
<sysroot>/lib/win16/<model>/       crt0.obj, libentry.obj (DLLs), quickwin.obj, libc.a,
                                   libclang_rt.builtins.a, libc++.a, libc++abi.a
<sysroot>/lib/win16/<model>/dll/   the libraries again for DLLs in the
                                   small and medium models (dll/eh: with
                                   C++ exceptions)
```


## Using it

`--target=i8086-pc-win16` makes Windows 3.x programs and DLLs (NE
executables) in the small, medium, compact and large models. Windows runs
them in protected mode, where segment arithmetic is invalid, so there is no
tiny or huge model.

```sh
clang --target=i8086-pc-win16 --sysroot=<sysroot> -Os hello.c -o hello.exe
clang --target=i8086-pc-win16 -mcmodel=large --sysroot=<sysroot> -Os \
    -shared mylib.c -o MYLIB.DLL
```

- A program has `WinMain` (from `<windows.h>`) or `main`. The C library is
  the DOS one: `printf` and files go through DOS, which Windows provides to
  programs (standard output is wherever Windows sends it; under Wine, the
  terminal). `malloc` takes memory from Windows (`GlobalAlloc` in compact
  and large, `LocalAlloc` in DGROUP otherwise).
- The headers (see [Headers](#headers)) declare the Windows 3.1 API.
  Every function of the Windows 3.1 DLLs is in `lib/win16/windows.lnk`
  (generated from Wine's `.spec` files by `tools/gen-win16-imports.py`,
  with the functions Wine has only as stubs), which clang passes to the
  linker, so declaring a function with `WINAPI` (`__far __pascal`) is
  enough to call it.
- The driver passes `-mwindows-prologue=exported`, so `__export` functions
  (window procedures, DLL entry points) get the Windows entry sequence.
- `-shared` makes a DLL. Its startup code (`libentry.obj`) sets up the local
  heap and runs constructors, then calls
  `int __far __pascal LibMain(HINSTANCE, WORD ds, WORD heapsize, LPSTR cmdline)`
  if the DLL has one; `WEP` runs destructors when it is unloaded. Export
  functions with `__export __far __pascal`. To link a program with a DLL,
  `python3 tools/win16-imports.py MYLIB.DLL > mylib.lnk` lists its
  exports as linker directives; pass them with `-Wl,@mylib.lnk`.
- Drivers: an installable driver (`.DRV`, as `OpenDriver` and MMSYSTEM
  load) is a DLL that exports
  `LRESULT __export WINAPI DriverProc(DWORD, HDRVR, UINT, LPARAM, LPARAM)`
  and passes what it doesn't handle to `DefDriverProc`. Build it with
  `-shared -o MYDRV.DRV`; `tests/win16/hellodrv.c` is one. Wine's
  `OpenDriver` does nothing for 16-bit programs, so the test calls
  `DriverProc` the way USER would. Windows 3.1 virtual device drivers
  (VxDs, 32-bit LE files) are made with win32-sdk's `win31-vxd.cfg`.
- Display drivers for Windows 95, 98 and Me: a minidriver is a DLL named
  `DISPLAY.DRV` that exports the GDI display driver functions at fixed
  ordinals, sets the mode in `Enable` and passes the drawing to the DIB
  engine (DIBENG.DLL). `<gdidefs.h>` has the GDI driver interface
  (`GDIINFO`, its capability bits, `DRAWMODE`), `<dibeng.h>` the DIB
  engine's (`DIBENGINE`, `DIB_Enable`, `CreateDIBPDevice`) and
  `DIBENG_LINK`, which makes the stubs that jump to the engine.
  `lib/win16/dibeng.lnk` imports the engine by ordinal (its 46 functions
  are the same in 95, 98 and Me). `tests/win16/display.c` is a minidriver
  for the VGA's 320x200 256-colour mode, a starting point rather than a
  driver to install; build it with

  ```sh
  clang --target=i8086-pc-win164.00 --sysroot=<sysroot> -shared \
    -mwindows-prologue=all display.c -o DISPLAY.DRV \
    -Wl,@<sysroot>/lib/win16/dibeng.lnk -Wl,@display.lnk
  ```

  where `display.lnk` (next to the test) exports the functions at their
  ordinals and makes the segments fixed. `-mwindows-prologue=all` gives
  every far function the DLL entry sequence without `__export`, which
  would export it a second time, by name. The display VxD's half, the
  mini-VDD, is made with win32-sdk (`vxd/minivdd.c`).
  `gdidefs.h` and `dibeng.h` are written from the DDK documentation. To
  compare them with the include files of a Windows 95 DDK that you have:

  ```sh
  python3 tools/check-ddk.py --clang <bin>/clang -I include dibeng.h \
    DDK/INC16/GDIDEFS.INC DDK/INC16/DIBENG.INC DDK/INC16/VALMODE.INC
  ```

  The DDK is not part of this project, and nothing from it goes into
  the repository. `BITMAP` and `RECT` show as different: the DDK's
  `BITMAP` is the device bitmap of a driver, not the one of `windows.h`.
- A DLL runs on the stack of the program that calls it, so `SS` is not
  `DS`. The compiler reaches locals through `SS`: far pointers to locals
  (all data pointers in compact and large) carry `SS`, structures are
  returned through far pointers, `va_list` is a far pointer, and copies
  and fills of locals are done inline. These hold in programs too, so the
  same libraries serve both. In the small and medium models a near
  pointer means `DS`, so DLL code (`-shared`, or `-mwindows-dll` when
  compiling with `-c`) keeps every local whose address escapes the
  function in a frame in DGROUP instead, and near pointers to locals, and
  C++ objects on the stack, work as in a program. Each task that calls
  the DLL gets its own 4 KiB region for these frames, from the DLL's heap;
  a DLL that needs more defines
  `unsigned short __win16_dll_frame_size = 8192;`. The C and C++ libraries
  for this are in `lib/win16/<model>/dll`, which clang links with
  `-shared`. Compact and large DLLs need none of it.
- `__near`, `__far` and `__huge` after the parameter list of a member
  function qualify `this`, as in Microsoft C++ 7: `int get() __far` takes
  a far `this`, so it works on an object anywhere, and `S() __far`
  constructs one. Before the name they choose the call, as for other
  functions (`int __far f()` is called with CALL FAR). A virtual function,
  or a member function that a pointer to member points to, uses the memory
  model's call, since vtables and member pointers hold code pointers of
  that kind. A later declaration without `__near` or `__far` keeps the
  first one's.
- Resources: `llvm-rc -win16` compiles a resource script to a 16-bit
  `.res` file (menus, dialogs, string tables, accelerators, icons,
  cursors, bitmaps, version information and raw data; not the 32-bit
  `MENUEX` and `DIALOGEX`). Strings are 8-bit, in the script's code page.
  `windows.h` can be included in the script (it defines the constants
  only when `RC_INVOKED` is set, as llvm-rc does). Give the `.res` file
  to clang with the objects, and the linker puts the resources in the NE
  file:

  ```sh
  llvm-rc -win16 -I <sysroot>/include -FO app.res app.rc
  clang --target=i8086-pc-win16 --sysroot=<sysroot> app.c app.res -o app.exe
  ```

  `llvm-windres --target=i8086-pc-win16 app.rc app.res` does the same.
- C++ works as on DOS, without exceptions or RTTI by default.
  `-fexceptions` works in programs and in DLLs, in every model. An
  exception must not cross from a DLL to its caller or back. Each task
  that calls a DLL has its own handlers and exceptions, found by its
  stack segment, so a task can yield inside a `try` or `catch` block. A
  DLL can serve 8 such tasks at a time.
- `-mquickwin` links a program with `main()` with a console window for
  its standard input, output and error, as Microsoft's QuickWin does. See
  [docs/quickwin.md](docs/quickwin.md).
- Wine reports 0 as the exit code of every 16-bit program.

### Windows versions

`i8086-pc-win16` with no version makes programs for protected mode, the
only mode of Windows 3.1 and later: the NE header expects Windows 3.0 and
is marked protected mode only, so Windows 3.0 runs the program in standard
or 386 enhanced mode and refuses to start it in real mode. A version after
`win16` sets the version the header expects, and Windows refuses a program
that expects a newer one. The minor version has two digits, as Windows
writes it: 3.10 is Windows 3.1.

| Triple | Windows | Header |
| --- | --- | --- |
| `i8086-pc-win16` | 3.0 (standard, 386 enhanced), 3.1, 3.11, 9x, NT | expects 3.0, protected mode only |
| `i8086-pc-win163.10` | 3.1 and later | expects 3.10, protected mode only |
| `i8086-pc-win163.00` | 3.0 in any mode, 3.1 and later | expects 3.0, real-mode safe |
| `i8086-pc-win162.03` | 2.x (2.03, 2.1, /286, /386), 3.x | expects 2.03, real-mode safe |
| `i8086-pc-win161.01` | 1.x, 2.x, 3.x | expects 1.01, real-mode safe |

Windows 3.x gives a program that expects a version before 3.0 the fixed
system font it was made for, and Windows 3.0 warns before it starts one.

Before 3.10 a program must also work in real mode, which Windows 1.x and
2.x always use and Windows 3.0 uses on an 8086 or with `win /r`. Real-mode
Windows moves and discards segments to make room, and only updates the
references it knows about: entry points, far pointers to them, and the
frames on the stack. So for these versions:

- Code segments are fixed, so they never move, and so are data segments in
  the compact and large models and in DLLs, where far pointers or code
  hold the data segment's address. clang asks the linker for this
  explicitly, although JWlink and wlink make a program's segments fixed
  unless told otherwise; a `-Wl,segment` directive that makes code
  moveable breaks real mode.
- Every far call is a single far-pointer relocation (also in the other
  targets), which real-mode Windows points at a thunk that loads the
  target's segment if it was discarded.
- A program lists only the modules it imports from. (JWlink used to list
  every module named in `windows.lnk`, so every program needed SHELL,
  TOOLHELP, MMSYSTEM and the other Windows 3.1 DLLs to load. This needs
  the fix in clang-retro/jwlink#3.)
- Before Windows 3.0, Windows loads an imported module from `MODULE.EXE`,
  not `MODULE.DLL`, so name a DLL for Windows 1.x and 2.x `MYLIB.EXE`
  (`clang -shared ... -o MYLIB.EXE`).
- `tools/ne-check.py --real-mode PROGRAM.EXE` checks a program for this:
  no moveable code, no protected-mode flag, and no separate segment or
  offset relocation to an import or a moveable segment. `--version 2.03`
  checks the expected version and `--protmode` the flag. It also lists the
  imported modules, and notes the ones that came with Windows 3.1 (SHELL,
  COMMDLG, TOOLHELP, VER, LZEXPAND, MMSYSTEM, ...).

The API follows the version too:

- `__WIN16_VERSION__` is the version from the triple (`0x0203` for
  `win162.03`, `0x030A` without one), and `<windows.h>` makes it `WINVER`
  unless the program sets that itself. Functions that came later are not
  declared (`GetWinFlags`, `wsprintf` and `lstrcmpi` need 3.0, for one).
- clang links a program for 1.x with `lib/win16/windows100.lnk`, one for
  2.x with `windows200.lnk` and one for 3.0 with `windows300.lnk`, which
  have the functions of that version, so a call to one that came later
  fails to link instead of failing to load on the old Windows. They also
  import the functions where the old version has them: in 1.x and 2.x,
  `AnsiNext`, `AnsiPrev`, `AnsiUpper`, `AnsiLower` and `lstrcmp` are KERNEL
  functions (Windows 3.0 moved them to USER), and up to 3.0 `RectVisible`
  is GDI.104, not GDI.465. The lists come from the import libraries of the
  Windows 1.04, 2.03 and 3.0 SDKs (`SLIBW.LIB`, `LIBW.LIB`):
  `python3 tools/gen-win16-imports.py --from-lib <SDK>/LIB/SLIBW.LIB
  <wine-src>/dlls`. (The 1.01 and 1.03 SDKs have the same list as 1.04.)
- `llvm-rc -win16-version 2.03` (or `llvm-windres
  --target=i8086-pc-win162.03`) writes resources for Windows 1.x and 2.x,
  and its preprocessor sees the same `WINVER`. Menus have no header and a
  byte of flags per item. Icons, cursors and bitmaps are the files of the
  1.x and 2.x SDK's icon editor (ICONEDIT), each one resource, with no icon
  or cursor groups; a Windows 3.x `.ico`, `.cur` or `.bmp` file is refused.
  Dialogs have no `FONT` or combo boxes, which it refuses too, and a
  `LISTBOX` is sorted and has a scroll bar (`LBS_STANDARD`) unless its
  style says otherwise, as the old resource compilers make it. Menus,
  dialogs, strings,
  accelerators, raw data, icons, cursors and bitmaps come out byte for byte
  as the resource compilers of the 1.04 and 2.03 SDKs write them, run in
  DOSBox, on the samples of the 2.03 SDK. Where they differ, the 2.03 one
  is wrong: it leaves the last two bytes off a bitmap (llvm-rc writes all
  of it, as the 1.04 one does), and gives a `LISTBOX` the text of the
  control before it. The old compilers let a script leave out commas, as in
  `CTEXT "Hello" -1, 0, 5, 154, 8`, which llvm-rc does not; add them. Wine
  does not load 1.x and 2.x icons, cursors or bitmaps, so these are checked
  as data only.

All of this is checked only in Wine, which runs every 16-bit program in
protected mode (it does load imported modules and reads menus the way the
expected version says, and reports the closest Windows version it has);
the programs have not been run on real Windows 1.x, 2.x or 3.0.


## Headers

The headers are the ones of the Windows 3.1 SDK, written for clang-retro
from the published API (AGPL-3.0-only, like the rest of this repository;
none of Microsoft's text is used):

| Header | For |
| --- | --- |
| `windows.h` | KERNEL, USER, GDI, KEYBOARD, SOUND, comm ports, installable drivers |
| `windowsx.h` | macro APIs, message crackers (`HANDLE_MSG`, `HANDLE_WM_*`, `FORWARD_WM_*`) and control macros (`Edit_*`, `ListBox_*`, ...) |
| `commdlg.h`, `cderr.h`, `dlgs.h` | the common dialogs (COMMDLG) |
| `shellapi.h` | SHELL: the registration database (`Reg*`), drag and drop, `ShellExecute` |
| `mmsystem.h` | MMSYSTEM: sound, waveform audio, MIDI, timers, joysticks, `mmio`, MCI |
| `toolhelp.h` | TOOLHELP: heaps, modules, tasks, stack traces, notifications |
| `ver.h` | VER: version information, `VS_VERSION_INFO` (include it in `.rc` files too) |
| `lzexpand.h` | LZEXPAND: compressed files |
| `dde.h`, `ddeml.h` | DDE messages, and the DDE Management Library (DDEML) |
| `print.h` | printer driver settings (`DM_*`, `DC_*`) and the spooler |
| `stress.h` | STRESS: using up resources, for testing |
| `gdidefs.h`, `dibeng.h` | display drivers: the GDI driver interface and the Windows 95 DIB engine (DIBENG) |
| `winsock.h` | Windows Sockets 1.1 (WINSOCK.DLL, which comes with the network software) |
| `ole.h`, `ole2.h`, `compobj.h`, `storage.h`, `dispatch.h`, `olenls.h`, `vfw.h`, `wing.h`, `sql.h`, `sqlext.h`, `mapi.h`, `penwin.h`, `skbapi.h` | the redistributable DLLs: OLE 1 and 2, Video for Windows, WinG, ODBC 2.0, Simple MAPI and Pen Windows (see [docs/headers.md](docs/headers.md)) |
| `w32sut.h`, `wownt16.h` | the Universal Thunk of Win32s and the generic thunks of Windows NT and 95 (see [docs/headers.md](docs/headers.md)) |
| `vbapi.h` | Visual Basic custom controls (VBX), with the stubs in `lib/win16/vbapi.lib` (see [docs/headers.md](docs/headers.md)) |

- `STRICT` makes each kind of handle a distinct type (a near pointer to a
  structure of its own), and the callback types prototypes, so the compiler
  catches a mixed-up handle. Without it, handles are `UINT`s as in the
  Windows 3.0 SDK. `HHOOK`, `HKEY` and the DDEML handles are 32 bits.
- The structures are packed (`#pragma pack(1)`) as Windows lays them
  out.
- Functions are declared only for the Windows versions that have them
  (see below). Those of the DLLs that came with Windows 3.1 (COMMDLG,
  SHELL, MMSYSTEM, TOOLHELP, VER, LZEXPAND, DDEML, STRESS) and WINSOCK are
  declared for 3.10, the version they need.
- With `RC_INVOKED` (in a resource script) the headers define only the
  constants.

`tools/check-headers.py` checks them:

```sh
python3 tools/check-headers.py --clang ~/llvm-build/bin/clang \
    --wine <wine-src>/dlls --mingw-sysroot <win32 sysroot>
```

It compiles every header for 1.01, 2.03, 3.00 and 3.10 and checks each
function against Wine's `.spec` files (the DLL that exports it, Pascal or
C, the size of each argument and of the result) and against that version's
import list, reports a function that an older version has but the headers
do not declare for it, and compares each integer constant with mingw-w64's
headers (an i686 sysroot, such as clang-retro/win32-sdk's), except the ones
Win32 changed. `tests/win16/sizes.c` checks the size of each structure.

## Redistributing the SDK

Every part of the Win16 SDK can be passed on: `NOTICE.md` lists the parts
and their licences. `tools/make-dist.sh PACKAGE win16-sdk.tar.xz` makes an
archive of the Win16 parts of an assembled clang-retro package (config
files, headers, import lists, the libraries of each model, the tools and
the licences in `share/licenses/win16-sdk/`), which unpacks over a
clang-retro package. Programs built with it link parts of picolibc, whose
notices (`COPYING.picolibc`) should go with them.

## Building the Windows libraries

They go into a DOS sysroot, so build that with clang-retro/dos-sdk and give
it this checkout; its `scripts/build-sysroot.sh` runs `build-sysroot.sh`
here after the DOS libraries:

```sh
LLVM_SRC=~/llvm-project PICOLIBC_SRC=~/picolibc BIN=~/llvm-build/bin \
WIN16_SDK=~/win16-sdk SYSROOT=$PWD/sysroot sh ~/dos-sdk/scripts/build-sysroot.sh
```

or on its own, into a sysroot that has the DOS libraries already:

```sh
LLVM_SRC=~/llvm-project PICOLIBC_SRC=~/picolibc BIN=~/llvm-build/bin \
DOS_SDK=~/dos-sdk SYSROOT=$PWD/sysroot sh build-sysroot.sh
```

picolibc's DOS layer serves Windows too (Windows programs call DOS for
files and the clock), with picolibc's `cross-clang-i8086-win16-<model>.txt`
cross files. The builtins and libc++ are built again with dos-sdk's
`scripts/build-builtins.sh` and `scripts/build-libcxx.sh` (`OS=win16`), as
Windows returns structures through far pointers in every model.
`DOS_SDK` defaults to `../dos-sdk` next to this checkout. `WIN16_MODELS=`
picks the models (default: small medium compact large) and `NO_CXX=1`
skips libc++.

## Tests

The tests run in Wine (with 16-bit support, as in the 32-bit or WoW64
builds):

```sh
BIN=~/llvm-build/bin SYSROOT=$PWD/sysroot LD=/path/to/jwlink \
DOS_SDK=~/dos-sdk sh tests/run-tests.sh
```

They build each test for the small, medium, compact and large models at
`-O0`, `-Os` and `-O2` (`MODELS=` and `OPTS=` pick others):

- `tests/win16/hello.c`: `main`, arguments, the heap, files and the clock.
- `tests/win16/api.c`: `WinMain` and KERNEL and USER calls through
  `<windows.h>`.
- `tests/win16/sizes.c`: the size of each structure in the headers.
- `tests/win16/ole.c`: the OLE 2 task allocator, GUIDs, `BSTR`s and
  `VARIANT`s (COMPOBJ and OLE2DISP).
- `tests/win16/windowsx.c`: every message cracker splits a message and its
  forwarder packs it back the same way, with and without `STRICT`, and
  the control macros compile.
- `tests/win16/testdll.c` with `tests/win16/dllapp.c`: a DLL with
  `LibMain`, exports and static data, called from a program, and its use
  of locals on the caller's stack, through far pointers and near ones
  (handed to the C library too).
- `tests/win16/cxxdll.cpp` with `tests/win16/cxxdllapp.c`: a C++ DLL with
  objects, strings and vectors on its stack.
- `tests/win16/ehdll.cpp` with `tests/win16/ehdllapp.c`: C++ exceptions
  thrown and caught inside a DLL.
- `tests/win16/res.rc` with `tests/win16/res.c`: resources compiled by
  `llvm-rc -win16`: strings, a menu, accelerators, a dialog, an icon, raw
  data and version information.
- dos-sdk's `tests/libc/nearfar.c`, `tests/libc/random.c` and
  `tests/cxx/except.cpp`, built for Windows.
- `tests/win16/gui.c`: a window, its message loop, painting and a timer.
  It needs a display: `DISPLAY`, or `xvfb-run` on `PATH`. `NO_GUI=1` skips
  it.
- `tests/win16/quickwin.c`: a `-mquickwin` program writes into its window
  and reads a line that the test types into it. It also needs a display.

## CI

dos-sdk's toolchain workflow (`.github/workflows/toolchain.yml`) checks
out this repository at `main`, or at the `win16_sdk_ref` it is given, and
builds the toolchain package with every sysroot. Its smoke test builds a
program for each Windows version, checks it with `ne-check.py` and runs it
in Wine.

## License

Copyright (C) clang-retro contributors.

The clang-retro Win16 SDK is free software under the GNU Affero General Public
License, version 3 only (`AGPL-3.0-only`); the full text is in
[LICENSE](LICENSE). If you distribute a program built with it, or let
people use a modified version over a network, you must offer the
program's complete source under the same license.

The display driver headers, `gdidefs.h` and `dibeng.h`, are under the
Apache License 2.0 with LLVM Exceptions (`Apache-2.0 WITH
LLVM-exception`), the licence of LLVM. The text is in
[LICENSE-Apache-2.0-WITH-LLVM-exception.txt](LICENSE-Apache-2.0-WITH-LLVM-exception.txt).

The sysroots it builds also hold picolibc and LLVM, each under its own
license; [NOTICE.md](NOTICE.md) lists them.

Each contributor keeps the copyright in their own work and contributes
it under the same license; see [CONTRIBUTING.md](CONTRIBUTING.md).
