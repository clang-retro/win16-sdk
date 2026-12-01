# Static libraries

Most functions of the Windows API are in DLLs. The linker gets them from
the import lists (`lib/windows.lnk`). Some functions of the Windows 3.1
SDK are not in a DLL. They are in static libraries that you link with
your program. This SDK has these static libraries:

| Library | Header | Functions |
| --- | --- | --- |
| `lib/win16/<model>/scrnsave.lib` | `scrnsave.h` | `WinMain`, `DefScreenSaverProc`, `DlgChangePassword`, `DlgGetPassword`, `DlgInvalidPassword`, `HelpMessageFilterHookFunction` |
| `lib/win16/libw.lib` | `windows.h` | the Windows Profiler: `ProfInsChk`, `ProfSetup`, `ProfSampRate`, `ProfStart`, `ProfStop`, `ProfClear`, `ProfFlush`, `ProfFinish` |
| `lib/win16/ver.lib` | `ver.h` | `GetWindowsDir`, `GetSystemDir` |
| `lib/win16/vbapi.lib` | `vbapi.h` | the Visual Basic custom control API (see [Headers](headers.md)) |

The paths are in the sysroot. `libw.lib` and `ver.lib` are for all memory
models, because their functions are far and use far pointers only.
`scrnsave.lib` is different for each memory model.

Put the library on the link command:

```sh
clang --target=i8086-pc-win16 --sysroot=<sysroot> -Os mysaver.c \
    <sysroot>/lib/win16/small/scrnsave.lib -o MYSAVER.SCR
```

## The screen saver library

`scrnsave.lib` has `WinMain`. Thus, a screen saver has no `WinMain` of
its own. The screen saver must have these items:

- `ScreenSaverProc`: the window procedure of the screen saver window.
  Send the messages that it does not use to `DefScreenSaverProc`.
- `ScreenSaverConfigureDialog`: the dialog procedure of the
  configuration dialog.
- `RegisterDialogClasses`: registers the window classes of the
  configuration dialog. Return `TRUE`.
- A dialog template with the ID `DLG_SCRNSAVECONFIGURE`.
- A string table with `idsScreenSaver`: Control Panel shows this text in
  the list of screen savers. The string must start with `SCRNSAVE :`.
- An icon with the ID `ID_APP`.

`scrnsave.h` declares `ScreenSaverProc` and `ScreenSaverConfigureDialog`
with `__export`. Thus, the compiler gives them the entry sequence of an
exported function. You do not have to write `__export` again.

### The command line

| Command line | Result |
| --- | --- |
| `/s` or `-s` | The library shows the screen saver window. |
| Any other text, or no text | The library shows the configuration dialog. |

### The screen saver window

The window covers the screen and does not show the cursor. It closes when
the user moves the mouse, clicks a mouse button or pushes a key, or when
an other program becomes active.

### Passwords

If the `PWProtected` key of the screen saver's section in `CONTROL.INI`
is not 0, the library asks for the password before the window closes. It
uses these dialog templates of the program:

| Template | Edit controls, in tab order |
| --- | --- |
| `DLG_ENTERPASSWORD` | the password |
| `DLG_CHANGEPASSWORD` | the old password, the new password, the new password again |
| `DLG_INVALIDPASSWORD` | none (a message with an OK button) |

The library finds the edit controls by their class. Thus, their control
IDs are not important. `IDOK` and `IDCANCEL` close the dialogs.

The library keeps the password in `CONTROL.INI`, in the key `Password`
of the section `[ScreenSaver]`. The value is a 32-bit hash of the
password, in hexadecimal. This is not the encoding of the Microsoft
library. Thus:

- A password that a screen saver of the Microsoft library set does not
  work with a screen saver of this library.
- A password that a screen saver of this library set does not work with
  a screen saver of the Microsoft library.

The hash does not keep the password safe. The Windows 3.1 password does
not keep it safe either.

### Strings

`WinMain` loads the strings of `scrnsave.h` (`szName`, `szIniFile`,
`szPassword` and the others) from the string table of the program. If a
string is not in the string table, the library uses an English default.

### Help

The configuration dialog has a message filter hook. When the user pushes
F1 in a dialog box, the hook posts `MyHelpMessage` to the dialog box. The
dialog procedure can then call `WinHelp` with `szHelpFile`.

## The Windows Profiler functions

The functions of `libw.lib` call the Windows Profiler (`VPROD.386`) with
interrupt 2Fh (AX = 4500h to 4507h). If the profiler is not loaded, the
functions do nothing, and `ProfInsChk` returns 0.

## GetWindowsDir and GetSystemDir

In the Windows 3.1 SDK, these functions are for installation programs,
which can also run on MS-DOS. The functions of `ver.lib` are for Windows
programs. They return the value of `GetWindowsDirectory` or
`GetSystemDirectory`, and they do not use `szAppDir`.
