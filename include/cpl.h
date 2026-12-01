/* cpl.h: Control Panel applets (.CPL files, Windows 3.1 SDK). A .CPL file
 * is a DLL that exports CPlApplet, an APPLET_PROC. Written for clang-retro
 * from the published API; Apache-2.0 WITH LLVM-exception, see the
 * win16-sdk LICENSE. */
#ifndef _CPL_H
#define _CPL_H
#define _INC_CPL

#include <windows.h>

#pragma pack(push, 1)

#ifdef __cplusplus
extern "C" {
#endif

/* Messages that Control Panel gets: WM_CPL_LAUNCH starts the applet with
 * the name in lParam; Control Panel answers with WM_CPL_LAUNCHED when the
 * applet stops. */
#define WM_CPL_LAUNCH (WM_USER + 1000)
#define WM_CPL_LAUNCHED (WM_USER + 1001)

/* The messages of CPlApplet. */
#define CPL_INIT 1
#define CPL_GETCOUNT 2
#define CPL_INQUIRE 3
#define CPL_SELECT 4
#define CPL_DBLCLK 5
#define CPL_STOP 6
#define CPL_EXIT 7
#define CPL_NEWINQUIRE 8

#ifndef RC_INVOKED
/* The entry point of an applet: LONG CALLBACK CPlApplet(HWND, UINT,
 * LPARAM, LPARAM). */
typedef LRESULT(CALLBACK *APPLET_PROC)(HWND, UINT, LPARAM, LPARAM);

/* CPL_INQUIRE: the resource IDs of the icon, the name and the
 * description. */
typedef struct tagCPLINFO {
  int idIcon;
  int idName;
  int idInfo;
  LONG lData;
} CPLINFO, *PCPLINFO, FAR *LPCPLINFO;

/* CPL_NEWINQUIRE: the icon and the strings themselves. */
typedef struct tagNEWCPLINFO {
  DWORD dwSize;
  DWORD dwFlags;
  DWORD dwHelpContext;
  LONG lData;
  HICON hIcon;
  char szName[32];
  char szInfo[64];
  char szHelpFile[128];
} NEWCPLINFO, *PNEWCPLINFO, FAR *LPNEWCPLINFO;
#endif

#ifdef __cplusplus
}
#endif

#pragma pack(pop)

#endif /* _CPL_H */
