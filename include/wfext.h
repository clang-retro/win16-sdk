/* wfext.h: File Manager extensions (Windows 3.1 SDK). An extension is a
 * DLL that exports FMExtensionProc, an FM_EXT_PROC, and that WINFILE.INI
 * names in its [AddOns] section. Written for clang-retro from the
 * published API; Apache-2.0 WITH LLVM-exception, see the win16-sdk
 * LICENSE. */
#ifndef _WFEXT_H
#define _WFEXT_H
#define _INC_WFEXT

#include <windows.h>

#pragma pack(push, 1)

#ifdef __cplusplus
extern "C" {
#endif

/* The longest name of the extension's menu. */
#define MENU_TEXT_LEN 40

/* The command IDs that an extension can use for its menu items. */
#define FMMENU_FIRST 1
#define FMMENU_LAST 99

/* The events that FMExtensionProc gets in place of a menu command. */
#define FMEVENT_LOAD 100
#define FMEVENT_UNLOAD 101
#define FMEVENT_INITMENU 102
#define FMEVENT_USER_REFRESH 103
#define FMEVENT_SELCHANGE 104

/* What FM_GETFOCUS returns: the window that has the focus. */
#define FMFOCUS_DIR 1
#define FMFOCUS_TREE 2
#define FMFOCUS_DRIVES 3
#define FMFOCUS_SEARCH 4

/* Messages that the extension sends to the File Manager window. */
#define FM_GETFOCUS (WM_USER + 0x0200)
#define FM_GETDRIVEINFO (WM_USER + 0x0201)
#define FM_GETSELCOUNT (WM_USER + 0x0202)
#define FM_GETSELCOUNTLFN (WM_USER + 0x0203)
#define FM_GETFILESEL (WM_USER + 0x0204)
#define FM_GETFILESELLFN (WM_USER + 0x0205)
#define FM_REFRESH_WINDOWS (WM_USER + 0x0206)
#define FM_RELOAD_EXTENSIONS (WM_USER + 0x0207)

#ifndef RC_INVOKED
/* FM_GETFILESEL: one selected file. */
typedef struct tagFMS_GETFILESEL {
  UINT wTime;
  UINT wDate;
  DWORD dwSize;
  BYTE bAttr;
  char szName[260];
} FMS_GETFILESEL, FAR *LPFMS_GETFILESEL;

/* FM_GETDRIVEINFO: the drive of the active window. */
typedef struct tagFMS_GETDRIVEINFO {
  DWORD dwTotalSpace;
  DWORD dwFreeSpace;
  char szPath[260];
  char szVolume[14];
  char szShare[128];
} FMS_GETDRIVEINFO, FAR *LPFMS_GETDRIVEINFO;

/* FMEVENT_LOAD: the extension fills in its menu. */
typedef struct tagFMS_LOAD {
  DWORD dwSize;
  char szMenuName[MENU_TEXT_LEN];
  HMENU hMenu;
  UINT wMenuDelta;
} FMS_LOAD, FAR *LPFMS_LOAD;

/* FMExtensionProc, and the undelete function that WINFILE.INI can name
 * in its [Settings] section. */
typedef DWORD(CALLBACK *FM_EXT_PROC)(HWND, UINT, LONG);
typedef DWORD(CALLBACK *FM_UNDELETE_PROC)(HWND, LPSTR);
#endif /* RC_INVOKED */

#ifdef __cplusplus
}
#endif

#pragma pack(pop)

#endif /* _WFEXT_H */
