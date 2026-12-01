# Completeness

**Completeness: 87%** of the Windows 3.1 SDK.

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
`#ifdef __cplusplus` blocks. Then it finds the names in these areas:

| Area | A reference item is | We have the item when |
| --- | --- | --- |
| Headers | a `.H` file in `sdk/INCLUDE` | `include/` has a file with the same name (the case is not important) |
| Functions | a function declaration | our headers declare a function, or define a macro, with the same name |
| Types | a `typedef` name | our headers define the name with `typedef` or as a macro |
| Constants and macros | a `#define` name that has a value or parameters | our headers define the name as a macro, a function or a type |
| Imports | an import definition (`IMPDEF`) in a reference `.LIB` file | `lib/windows.lnk` has the same module and ordinal (or the same module and name, if the entry has no ordinal) |

The scanner does not look at `#if` conditions. Thus, a name counts if a
header has it for one Windows version or more.

The completeness is the mean of the five area percentages. Each area has
the same weight, so that the large number of constants does not hide
the other areas.

## Result

Measured on 2026-12-01.

| Area | Have | Reference | Percent |
| --- | ---: | ---: | ---: |
| Headers | 16 | 25 | 64% |
| Functions | 998 | 1069 | 93% |
| Types | 469 | 543 | 86% |
| Constants and macros | 3850 | 4193 | 92% |
| Imports | 1150 | 1164 | 99% |
| **Completeness** | | | **87%** |

### Functions for each reference header

The table shows only the reference headers that declare functions.

| Reference header | Functions we have | Functions | Percent |
| --- | ---: | ---: | ---: |
| `COMMDLG.H` | 9 | 9 | 100% |
| `DDEML.H` | 27 | 27 | 100% |
| `LZEXPAND.H` | 10 | 10 | 100% |
| `MMSYSTEM.H` | 111 | 117 | 95% |
| `OLE.H` | 66 | 66 | 100% |
| `PENWIN.H` | 49 | 52 | 94% |
| `PENWOEM.H` | 0 | 7 | 0% |
| `PRINT.H` | 8 | 15 | 53% |
| `SCRNSAVE.H` | 0 | 8 | 0% |
| `SHELLAPI.H` | 14 | 14 | 100% |
| `STRESS.H` | 11 | 11 | 100% |
| `TOOLHELP.H` | 34 | 34 | 100% |
| `VER.H` | 8 | 10 | 80% |
| `WINDOWS.H` | 651 | 681 | 96% |
| `WINMEM32.H` | 0 | 8 | 0% |

## Items that are not in the SDK

### Headers (9)

`COLORDLG.H`, `CPL.H`, `CUSTCNTL.H`, `DRIVINIT.H`, `LZDOS.H`, `PENWOEM.H`, `SCRNSAVE.H`, `WFEXT.H`, `WINMEM32.H`.

These headers are for the screen saver library (`SCRNSAVE.H`), Control
Panel applets (`CPL.H`), custom controls for the dialog editor
(`CUSTCNTL.H`), File Manager extensions (`WFEXT.H`), the 32-bit memory
API of WINMEM32 (`WINMEM32.H`), pen drivers (`PENWOEM.H`) and old names
(`COLORDLG.H`, `DRIVINIT.H`, `LZDOS.H`).

### Functions (71)

`CloseRecognizer`, `ConfigRecognizer`, `CreatePQ`, `DebugOutput`, `DefScreenSaverProc`, `DeletePQ`, `DeleteSpoolPage`, `DlgChangePassword`, `DlgGetPassword`, `DlgInvalidPassword`, `DrvClose`, `DrvDefDriverProc`, `DrvGetModuleHandle`, `DrvOpen`, `DrvSendMessage`, `ExtractPQ`, `GetSystemDebugState`, `GetSystemDir`, `GetWinDebugInfo`, `GetWinMem32Version`, `GetWindowsDir`, `Global16PointerAlloc`, `Global16PointerFree`, `Global32Alloc`, `Global32CodeAlias`, `Global32CodeAliasFree`, `Global32Free`, `Global32Realloc`, `GlobalAddAtom`, `GlobalDeleteAtom`, `GlobalFindAtom`, `GlobalGetAtomName`, `HelpMessageFilterHookFunction`, `InitRecognizer`, `InsertPQ`, `IsPenAware`, `LimitEmsPages`, `LockInput`, `MinPQ`, `MulDiv`, `PenPacket`, `ProfClear`, `ProfFinish`, `ProfFlush`, `ProfInsChk`, `ProfSampRate`, `ProfSetup`, `ProfStart`, `ProfStop`, `QuerySendMessage`, `RecognizeDataInternal`, `RecognizeInternal`, `RegisterDialogClasses`, `RegisterPenApp`, `ScreenSaverConfigureDialog`, `ScreenSaverProc`, `SetSwapAreaSize`, `SetWinDebugInfo`, `SizePQ`, `SpoolFile`, `SwapRecording`, `SwitchStackBack`, `SwitchStackTo`, `TrainContextInternal`, `TrainInkInternal`, `ValidateCodeSegments`, `ValidateFreeSpaces`, `WNetAddConnection`, `WNetCancelConnection`, `WNetGetConnection`, `mmioRename`.

### Types (74)

Most of the types that are not in the SDK are `NP` (near pointer) and `P`
names for structures that the SDK has, and the types of the headers that
are not in the SDK.

### Imports (14)

`KEYBOARD.GETBIOSKEYPROC`, `MMSYSTEM.MCIPARSECOMMAND`, `PENWIN.DRIVERPROC`, `PENWIN.WEP`, `USER.HARDWARE_EVENT`, `WIN87EM.FPMATH`, `WINMEM32.GETWINMEM32VERSION`, `WINMEM32.GLOBAL16POINTERALLOC`, `WINMEM32.GLOBAL16POINTERFREE`, `WINMEM32.GLOBAL32ALLOC`, `WINMEM32.GLOBAL32CODEALIAS`, `WINMEM32.GLOBAL32CODEALIASFREE`, `WINMEM32.GLOBAL32FREE`, `WINMEM32.GLOBAL32REALLOC`.

### Constants and macros

Use `--missing` to get the full list. The large groups are:

- The `OBM_`, `OCR_` and `OIC_` resource numbers (`OEMRESOURCE`).
- The `ERR_`, `DBF_` and `DBO_` values of the error log and of the debug
  version of Windows.
- The `WN_` network error values.
- The constants of the headers that are not in the SDK.

## Update this page

Do the measurement again after a change to `include/` or `lib/`. Then
change the tables on this page and the percentage in `README.md`.
