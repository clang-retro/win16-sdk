/* scrnsave.h: the screen saver library (scrnsave.lib, Windows 3.1 SDK).
 * The library has WinMain and the screen saver window. The program gives
 * ScreenSaverProc, ScreenSaverConfigureDialog and RegisterDialogClasses,
 * a string table with idsScreenSaver (the description in Control Panel)
 * and the icon ID_APP. Refer to docs/libraries.md. Written for clang-retro
 * from the published API; Apache-2.0 WITH LLVM-exception, see the
 * win16-sdk LICENSE. */
#ifndef _SCRNSAVE_H
#define _SCRNSAVE_H
#define _INC_SCRNSAVE

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The icon of the screen saver. */
#define ID_APP 100

/* The dialogs of the library (the program gives the template of
 * DLG_SCRNSAVECONFIGURE). */
#define DLG_CHANGEPASSWORD 2000
#define DLG_ENTERPASSWORD 2001
#define DLG_INVALIDPASSWORD 2002
#define DLG_SCRNSAVECONFIGURE 2003

/* The string table. */
#define idsIsPassword 1000
#define idsIniFile 1001
#define idsScreenSaver 1002
#define idsPassword 1003
#define idsDifferentPW 1004
#define idsChangePW 1005
#define idsBadOldPW 1006
#define idsAppName 1007
#define idsNoHelpMemory 1008
#define idsHelpFile 1009

/* A style for dialog controls. */
#define WS_GT (WS_GROUP | WS_TABSTOP)

/* Sizes of the strings below. */
#define MAXFILELEN 13
#define TITLEBARNAMELEN 40
#define BUFFLEN 255

#ifndef RC_INVOKED
/* The program gives these. They are __export functions, so a definition
 * without __export is one too: Windows calls them with the data segment
 * of the program. */
LRESULT __export WINAPI ScreenSaverProc(HWND, UINT, WPARAM, LPARAM);
BOOL __export WINAPI ScreenSaverConfigureDialog(HWND, UINT, WPARAM, LPARAM);
BOOL __cdecl RegisterDialogClasses(HINSTANCE);

/* The library gives these. ScreenSaverProc sends the messages it does not
 * use to DefScreenSaverProc. */
LRESULT WINAPI DefScreenSaverProc(HWND, UINT, WPARAM, LPARAM);
BOOL __export WINAPI DlgChangePassword(HWND, UINT, WPARAM, LPARAM);
BOOL __export WINAPI DlgGetPassword(HWND, UINT, WPARAM, LPARAM);
BOOL __export WINAPI DlgInvalidPassword(HWND, UINT, WPARAM, LPARAM);
DWORD __export WINAPI HelpMessageFilterHookFunction(int, WORD, LPMSG);

extern HINSTANCE hMainInstance;
extern HWND hMainWindow;
extern char szName[TITLEBARNAMELEN];
extern char szIsPassword[22];
extern char szIniFile[MAXFILELEN];
extern char szScreenSaver[22];
extern char szPassword[16];
extern char szDifferentPW[BUFFLEN];
extern char szChangePW[30];
extern char szBadOldPW[BUFFLEN];
extern char szHelpFile[MAXFILELEN];
extern char szNoHelpMemory[BUFFLEN];
extern UINT MyHelpMessage;
extern HOOKPROC fpMessageFilter;
#endif /* RC_INVOKED */

#ifdef __cplusplus
}
#endif

#endif /* _SCRNSAVE_H */
