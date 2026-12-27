# Headers

The headers are the ones of the Windows 3.1 SDK, written for clang-retro
from the published API (Apache-2.0 WITH LLVM-exception, like the rest of this repository;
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
| `ole.h`, `ole2.h`, `compobj.h`, `storage.h`, `dispatch.h`, `olenls.h`, `vfw.h`, `wing.h`, `sql.h`, `sqlext.h`, `mapi.h`, `penwin.h`, `skbapi.h` | the redistributable DLLs: OLE 1 and 2, Video for Windows, WinG, ODBC 2.0, Simple MAPI and Pen Windows (refer to [docs/headers.md](headers.md)) |
| `w32sut.h`, `wownt16.h` | the Universal Thunk of Win32s and the generic thunks of Windows NT and 95 (refer to [docs/headers.md](headers.md)) |
| `vbapi.h` | Visual Basic custom controls (VBX), with the stubs in `lib/win16/vbapi.lib` (refer to [docs/headers.md](headers.md)) |
| `scrnsave.h` | screen savers, with the library `scrnsave.lib` (refer to [Static libraries](libraries.md)) |
| `cpl.h` | Control Panel applets (`.CPL` files, `CPlApplet`) |
| `custcntl.h` | custom controls for the Dialog Editor |
| `wfext.h` | File Manager extensions (`FMExtensionProc`) |
| `colordlg.h` | the control IDs of the Color common dialog, for a custom template |
| `winmem32.h` | WINMEM32: 32-bit memory for 16-bit programs (Windows 3.0 and 3.1) |
| `penwoem.h` | the interface of a Pen Windows 1.0 handwriting recognizer |
| `drivinit.h`, `lzdos.h` | old names of `print.h` and `lzexpand.h` |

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

## The redistributable DLLs

These headers are for DLLs that a program installs with it on Windows 3.1
(or that Windows 3.1 has). Their functions are declared for 3.10 only.

| Header | DLL | API |
| --- | --- | --- |
| `ole.h` | OLECLI, OLESVR | OLE 1.0 clients and servers |
| `compobj.h`, `scode.h`, `initguid.h` | COMPOBJ | OLE 2: GUIDs, `HRESULT`, `IUnknown`, `IClassFactory`, `IMalloc`, `Co*` |
| `storage.h` | STORAGE | OLE 2 structured storage: `IStorage`, `IStream`, `ILockBytes`, `Stg*` |
| `ole2.h`, `moniker.h`, `dvobj.h` | OLE2 | OLE 2 data transfer, drag and drop, persistence, compound documents, monikers, in-place activation, `Ole*` |
| `dispatch.h`, `olenls.h` | OLE2DISP, TYPELIB, OLE2NLS | OLE Automation: `IDispatch`, `VARIANT`, `BSTR`, `SAFEARRAY`, `ITypeInfo`, `ITypeLib`, `IErrorInfo`; locales |
| `vfw.h` | MSVIDEO, AVIFILE | Video for Windows 1.1: DrawDib, the compression manager, MCIWnd, AVI files |
| `wing.h` | WING | WinG 1.0 |
| `sql.h`, `sqlext.h` | ODBC | ODBC 2.0, core, level 1 and level 2 |
| `mapi.h` | MAPI | Simple MAPI 1.0 |
| `penwin.h`, `skbapi.h` | PENWIN | Pen Windows 1.0 (Windows for Pen Computing) and, with `PENVER` 0x0200, the 16-bit API of Pen Services 2.0 |
| `w32sut.h` | WIN32S16 | The Universal Thunk of Win32s: a Win32 program on Windows 3.1 calls a 16-bit DLL |
| `wownt16.h` | KERNEL | The generic thunks: a 16-bit program calls a 32-bit DLL on Windows NT 3.5 and later and on Windows 95 and later |
| `vbapi.h` | (Visual Basic) | The Visual Basic 1.0, 2.0 and 3.0 custom control interface (VBX); the functions are in `vbapi.lib` |

The 16-bit OLE 2 rules are not the 32-bit ones:

- The API functions are `FAR PASCAL` (`STDAPI`). The interface methods are
  `FAR CDECL`, with the object pointer as the first argument.
- Strings are `char` strings. `OLECHAR` is `char`, and `BSTR` is
  `char FAR *`.
- The `E_*` codes are `0x80000001` to `0x80000009`. Win32 changed them to
  `0x8000400x`.
- `SAFEARRAY` has 16-bit `cbElements` and `cLocks`, and a `handle`.
- In C, an interface is a structure with a `lpVtbl` pointer. Call a
  method as `p->lpVtbl->Release(p)`.
- In C++ in the large and huge models, an interface is a class with pure
  virtual methods. Call a method as `p->Release()`. The C++ object layout
  in these models is the same as the layout of an OLE object. In the
  other models, and when you define `CINTERFACE`, C++ uses the C form.
- In C++, `REFIID`, `REFCLSID` and `REFGUID` are references, and GUIDs
  have `==` and `!=`. In C, they are pointers.
- The GUIDs (`IID_IUnknown` and the rest) are far data that COMPOBJ, OLE2,
  OLE2DISP and AVIFILE export. To define a GUID of your own, include
  `initguid.h` in one source file before `DEFINE_GUID`.
- In C, `VARIANT` has its union in `u`. In C++, the union has no name
  (`v.lVal`), but `NONAMELESSUNION` gives the name `u`. The `V_` macros
  work in the two forms. The member `bool` is `boolVal` in C++ and C23,
  where `bool` is a keyword.
- `dispatch.h` declares the Win32 `VT_` types (`VT_I1`, `VT_UI4` and
  others) for code that is shared with Win32. 16-bit OLE does not make
  these types.
- OLE 1 (`ole.h`) and OLE 2 (`ole2.h`) have types and functions with the
  same names, such as `LPOLEOBJECT` and `OleCreate`. Do not include the
  two headers in one source file. The import names of the OLE 2
  functions `OleCreate`, `OleCreateFromFile`, `OleDraw`,
  `OleLoadFromStream` and `OleSaveToStream` are `OLE2_OLECREATE` and the
  others, so that a program does not import the OLE 1 function.

The ODBC and MAPI imports are by name, because Wine has no `.spec` files
for those DLLs to give the ordinals. The PENWIN imports are by ordinal,
from the names and ordinals of `PENWIN.LIB` in the Windows 3.1 SDK and in
the 16-bit libraries of the Win32 SDK. `RemovePenDataStrokes` is imported
by name, because Pen Windows 1.0 and Pen Services 2.0 give it different
ordinals. The WIN32S16 imports are by name, with the names spelled as
WIN32S16.DLL exports them (`UTLinearToSelectorOffset`). The other imports
are by ordinal, from Wine's `.spec` files.

### Pen Windows

- `PENVER` is the Pen Windows version that the program needs. The default
  is 0x0100, Pen Windows 1.0 on Windows 3.1. With 0x0100, the header
  declares only the functions of Pen Windows 1.0, and `DestroyPenData`
  and `EndEnumStrokes` are macros, as in Pen Windows 1.0. Define `PENVER`
  as 0x0200 for the 16-bit API of Pen Services 2.0.
- `ALC_ALL`, `ALC_RESERVED` and `BXS_MASK` have the values of the
  version that `PENVER` selects.
- Each pointer in a structure or a parameter is a far pointer.
- The types and the constants come from mingw-w64's `penwin.h` (public
  domain). The structures have the 16-bit sizes, because `int` and `UINT`
  are 16 bits. The functions are the functions of each version's
  `PENWIN.LIB`.
- Wine has no PENWIN.DLL. `tests/win16/penut.c` makes a DLL that calls
  Pen Windows, and the test checks the imports of the DLL.

### The Universal Thunk and the generic thunks

- `w32sut.h` serves the two halves of a Universal Thunk. A 16-bit target
  gets the 16-bit half (`W32SUT_16`): `UT16CBPROC`,
  `UTLinearToSelectorOffset` and `UTSelectorOffsetToLinear`. A 32-bit
  target gets the Win32 half (`W32SUT_32`): `UT32PROC`, `UTRegister` and
  `UTUnRegister`, which are in the KERNEL32 import library of win32-sdk's
  sysroots. To use the header in a Win32 program, add the win16-sdk
  `include` directory after the sysroot's headers
  (`-idirafter <win16-sdk>/include`).
- The 16-bit DLL exports the two functions whose names the Win32 program
  gives to `UTRegister`: an init function,
  `DWORD FAR PASCAL UTInit(UT16CBPROC, LPVOID)`, and a proc function,
  `DWORD FAR PASCAL UTProc(LPVOID, DWORD)`.
- `wownt16.h` declares `LoadLibraryEx32W`, `GetProcAddress32W`,
  `FreeLibrary32W`, `GetVDMPointer32W` and `CallProcEx32W` (a `CDECL`
  function, `_CallProcEx32W` in the import list). KERNEL has them from
  Windows NT 3.5 and Windows 95 on. Windows 3.1 does not have them.

### Visual Basic custom controls (VBX)

- A custom control is a DLL with the extension `.VBX`. It exports
  `VBINITCC`, `VBTERMCC` and `VBGetModelInfo`, which `vbapi.h` declares.
  `FAR PASCAL` gives them the upper-case names that Visual Basic looks
  for. `VBINITCC` registers each `MODEL` with `VBRegisterModel`.
- The `VB` functions are not in an import list. Visual Basic puts the
  address of its dispatcher at offset 0x20 of its stack segment, and each
  function is a stub that jumps there with the number of the function in
  `BX`. The stubs are in `lib/win16/vbapi.lib` of the sysroot, which has
  one library for all the memory models. Give its path to the link:
  `clang --config=win31.cfg -shared ctl.c $SYSROOT/lib/win16/vbapi.lib -o CTL.VBX`.
- The structures are packed to 1 byte, and their pointers to names and
  lists (`PSTR`, `NPPROPLIST`) are near pointers to the data segment of
  the VBX. Use the small or the medium memory model.
- The function numbers come from the `VBAPI.LIB` of the Visual Basic 3.0
  Professional Edition Control Development Kit. `VBGetVersion` gives
  `VB100_VERSION` when the dispatcher is the one of Visual Basic 1.0, as
  that library does.
- Wine has no Visual Basic. `tests/win16/vbxctl.c` makes a VBX, and the
  test checks its imports and exports and the sizes of the structures.

## Checking the headers
