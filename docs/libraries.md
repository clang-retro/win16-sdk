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
| `lib/win16/vbapi.lib` | `vbapi.h` | the Visual Basic custom control API (refer to [Headers](headers.md)) |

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

If the `PWProtected` key is not 0, the library asks for the password
before the window closes. The key is in `CONTROL.INI`, in the section
that has the name of the `idsAppName` string. The library uses these
dialog templates of the program:

| Template | Edit controls (control ID) |
| --- | --- |
| `DLG_ENTERPASSWORD` | the password (6Bh) |
| `DLG_CHANGEPASSWORD` | the old password (68h), the new password (69h), the new password again (6Ah) |
| `DLG_INVALIDPASSWORD` | none (a message with an OK button) |

These are the control IDs of the Windows 3.1 library. If a dialog does
not have a control with one of these IDs, the library uses the edit
controls in tab order. `IDOK` and `IDCANCEL` close the dialogs. A
password has a maximum of 20 characters.

If there is no password, `DLG_CHANGEPASSWORD` disables the old password
control.

### The password format

The library keeps the password in `CONTROL.INI`, in the key `Password`
of the section `[ScreenSaver]`. The format is the same as the format of
the Windows 3.1 library. Thus, a password that one library sets works
with a screen saver of the other library.

The library encodes a password in these steps:

1. It changes the password to upper case with `AnsiUpper`.
2. It makes two passes on the characters. A password of one character
   gets one pass. The first pass goes from the first character to the
   last character. The second pass goes from the last character to the
   first character.
3. In each pass, it changes each character with keys, in this order:
   - The first character of the pass: the length of the password, then
     2Ah.
   - Each other character: the length of the password, the index of the
     character (from 0), then the character before it in the pass. That
     character is already changed.
4. A key changes a character to the character XOR the key (low 8 bits).
   If the result is 20h or less, 7Fh to 90h, 93h to 9Fh, `[`, `]` or
   `=`, the character does not change. Thus, the encoded password can
   always go in an INI file.

The library compares the encoded password with the stored value with
`lstrcmpi`. If there is no stored value, only an empty password is
correct.

The encoding does not keep the password safe.

`tests/pwenc-test.c` compares the encoding with values from the Windows
3.1 library.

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
