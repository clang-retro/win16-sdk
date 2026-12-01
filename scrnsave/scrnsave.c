/* scrnsave.c: the screen saver library (scrnsave.lib) for scrnsave.h.
 * Written for clang-retro from the published API; Apache-2.0 WITH
 * LLVM-exception, see the win16-sdk LICENSE.
 *
 * The library has WinMain. It reads the command line: "/s" (or "-s")
 * shows the screen saver window, and any other command line shows the
 * configuration dialog of the program (DLG_SCRNSAVECONFIGURE). The screen
 * saver window covers the screen, hides the cursor, and closes when the
 * user moves the mouse, clicks or types. If password protection is on, it
 * asks for the password first.
 *
 * The password is in CONTROL.INI, [ScreenSaver] Password=, in the encoding
 * that Windows 3.1 uses (upper case, then two passes of a bit-mixing
 * function). Thus, a screen saver of this library and a screen saver of the
 * Windows 3.1 SDK library accept the same passwords. Refer to
 * docs/libraries.md. */
#define STRICT
#include <windows.h>
#include <scrnsave.h>
#include "pwenc.h"

/* The globals of scrnsave.h. WinMain fills the strings from the string
 * table of the program, or with the defaults below. */
HINSTANCE hMainInstance;
HWND hMainWindow;
char szName[TITLEBARNAMELEN];
char szIsPassword[22];
char szIniFile[MAXFILELEN];
char szScreenSaver[22];
char szPassword[16];
char szDifferentPW[BUFFLEN];
char szChangePW[30];
char szBadOldPW[BUFFLEN];
char szHelpFile[MAXFILELEN];
char szNoHelpMemory[BUFFLEN];
UINT MyHelpMessage;
HOOKPROC fpMessageFilter;

/* The class of the screen saver window. */
static const char class_name[] = "WindowsScreenSaverClass";

/* The hook of HelpMessageFilterHookFunction. */
static HHOOK help_hook;

/* The cursor position when the window opened, and the state of the
 * window. */
static POINT start_pos;
static BOOL have_pos;
static BOOL closing;

/* Loads string ID of the program into BUF (SIZE bytes). If the program
 * has no such string, copies DEF. */
static void load(UINT id, char FAR *buf, int size, const char FAR *def) {
  if (LoadString(hMainInstance, id, buf, size) <= 0) {
    lstrcpyn(buf, def, size);
  }
}

/* The maximum length of a password, and the size of a password buffer. */
#define PW_MAX 20
#define PW_SIZE (PW_MAX + 1)

/* The control IDs of the password dialogs of Windows 3.1. If a dialog has
 * no control with the ID, the library uses the edit controls in tab
 * order. */
#define ID_OLD_PW 0x68
#define ID_NEW_PW 0x69
#define ID_AGAIN_PW 0x6A
#define ID_ENTER_PW 0x6B

/* Changes the password PW in place to the text that CONTROL.INI keeps:
 * upper case, then encoded. */
static void convert(char FAR *pw) {
  AnsiUpper(pw);
  encode(pw);
}

/* Reads the stored password (encoded) into BUF (PW_SIZE bytes). */
static void stored_password(char FAR *buf) {
  GetPrivateProfileString(szScreenSaver, szPassword, "", buf, PW_SIZE,
                          szIniFile);
}

/* Returns TRUE when password protection is on for this screen saver. */
static BOOL password_on(void) {
  return GetPrivateProfileInt(szName, szIsPassword, 0, szIniFile) != 0;
}

/* Returns TRUE when PW is the stored password. PW changes to its encoded
 * form. An empty stored password accepts only an empty PW. */
static BOOL password_ok(char FAR *pw) {
  char stored[PW_SIZE];
  stored_password(stored);
  convert(pw);
  return lstrcmpi(pw, stored) == 0;
}

/* Returns the Nth edit control (from 0) of dialog DLG, in tab order. */
static HWND nth_edit(HWND dlg, int n) {
  HWND w;
  char cls[8];
  for (w = GetWindow(dlg, GW_CHILD); w; w = GetWindow(w, GW_HWNDNEXT)) {
    GetClassName(w, cls, sizeof cls);
    if (lstrcmpi(cls, "Edit") == 0 && n-- == 0)
      return w;
  }
  return NULL;
}

/* Returns the password edit control of DLG: the control with the ID ID,
 * or else the Nth edit control (from 0) in tab order. */
static HWND pw_edit(HWND dlg, int id, int n) {
  HWND e = GetDlgItem(dlg, id);
  return e ? e : nth_edit(dlg, n);
}

/* Copies the text of a password edit control of DLG into BUF (PW_SIZE
 * bytes). ID and N find the control, as for pw_edit. */
static void edit_text(HWND dlg, int id, int n, char FAR *buf) {
  HWND e = pw_edit(dlg, id, n);
  buf[0] = 0;
  if (e)
    GetWindowText(e, buf, PW_SIZE);
}

/* Removes the text of a password edit control of DLG. */
static void clear_edit(HWND dlg, int id, int n) {
  HWND e = pw_edit(dlg, id, n);
  if (e)
    SetWindowText(e, "");
}

/* The dialog DLG_ENTERPASSWORD: the edit control 6Bh (or the first edit
 * control) gets the password. IDOK checks it. The dialog ends with TRUE
 * for a good password. */
BOOL WINAPI DlgGetPassword(HWND dlg, UINT msg, WPARAM wp, LPARAM lp) {
  char pw[PW_SIZE];
  (void)lp;
  switch (msg) {
  case WM_INITDIALOG: {
    HWND e = pw_edit(dlg, ID_ENTER_PW, 0);
    if (e) {
      SendMessage(e, EM_LIMITTEXT, PW_MAX, 0L);
      SetFocus(e);
      return FALSE;
    }
    return TRUE;
  }
  case WM_COMMAND:
    if (wp == IDOK) {
      edit_text(dlg, ID_ENTER_PW, 0, pw);
      if (password_ok(pw)) {
        EndDialog(dlg, TRUE);
      } else {
        DialogBox(hMainInstance, MAKEINTRESOURCE(DLG_INVALIDPASSWORD), dlg,
                  (DLGPROC)DlgInvalidPassword);
        clear_edit(dlg, ID_ENTER_PW, 0);
      }
      return TRUE;
    }
    if (wp == IDCANCEL) {
      EndDialog(dlg, FALSE);
      return TRUE;
    }
    break;
  }
  return FALSE;
}

/* The dialog DLG_INVALIDPASSWORD: a message that closes with IDOK or
 * IDCANCEL. */
BOOL WINAPI DlgInvalidPassword(HWND dlg, UINT msg, WPARAM wp, LPARAM lp) {
  (void)lp;
  if (msg == WM_INITDIALOG)
    return TRUE;
  if (msg == WM_COMMAND && (wp == IDOK || wp == IDCANCEL)) {
    EndDialog(dlg, wp == IDOK);
    return TRUE;
  }
  return FALSE;
}

/* The dialog DLG_CHANGEPASSWORD. Its edit controls are the old password
 * (68h), the new password (69h) and the new password again (6Ah), or else
 * the first three edit controls. If there is no stored password, the old
 * password control is disabled. IDOK checks the old password and that the
 * two new ones are the same, then writes the new one. */
BOOL WINAPI DlgChangePassword(HWND dlg, UINT msg, WPARAM wp, LPARAM lp) {
  static const int ids[3] = {ID_OLD_PW, ID_NEW_PW, ID_AGAIN_PW};
  char old_pw[PW_SIZE], new_pw[PW_SIZE], again[PW_SIZE];
  int i;
  (void)lp;
  switch (msg) {
  case WM_INITDIALOG:
    stored_password(old_pw);
    for (i = 0; i < 3; i++) {
      HWND e = pw_edit(dlg, ids[i], i);
      if (e)
        SendMessage(e, EM_LIMITTEXT, PW_MAX, 0L);
    }
    if (!old_pw[0]) {
      HWND e = pw_edit(dlg, ID_OLD_PW, 0);
      if (e)
        EnableWindow(e, FALSE);
      e = pw_edit(dlg, ID_NEW_PW, 1);
      if (e) {
        SetFocus(e);
        return FALSE;
      }
    }
    return TRUE;
  case WM_COMMAND:
    if (wp == IDOK) {
      edit_text(dlg, ID_OLD_PW, 0, old_pw);
      edit_text(dlg, ID_NEW_PW, 1, new_pw);
      edit_text(dlg, ID_AGAIN_PW, 2, again);
      if (!password_ok(old_pw)) {
        MessageBox(dlg, szBadOldPW, szChangePW, MB_OK | MB_ICONSTOP);
        for (i = 0; i < 3; i++)
          clear_edit(dlg, ids[i], i);
        return TRUE;
      }
      if (lstrcmpi(new_pw, again) != 0) {
        MessageBox(dlg, szDifferentPW, szChangePW, MB_OK | MB_ICONSTOP);
        clear_edit(dlg, ID_NEW_PW, 1);
        clear_edit(dlg, ID_AGAIN_PW, 2);
        return TRUE;
      }
      convert(new_pw);
      WritePrivateProfileString(szScreenSaver, szPassword, new_pw, szIniFile);
      EndDialog(dlg, TRUE);
      return TRUE;
    }
    if (wp == IDCANCEL) {
      EndDialog(dlg, FALSE);
      return TRUE;
    }
    break;
  }
  return FALSE;
}

/* A WH_MSGFILTER hook for the dialogs of the program: F1 in a dialog box
 * posts MyHelpMessage to the dialog, which can then call WinHelp with
 * szHelpFile. */
DWORD WINAPI HelpMessageFilterHookFunction(int code, WORD wp, LPMSG msg) {
  if (code >= 0 && code == MSGF_DIALOGBOX && msg->message == WM_KEYDOWN &&
      msg->wParam == VK_F1) {
    HWND dlg = msg->hwnd;
    while (GetParent(dlg) && (GetWindowLong(dlg, GWL_STYLE) & WS_CHILD))
      dlg = GetParent(dlg);
    PostMessage(dlg, MyHelpMessage, 0, 0L);
    return 1;
  }
  return (DWORD)CallNextHookEx(help_hook, code, wp, (LPARAM)msg);
}

/* Asks for the password if protection is on. Returns TRUE when the screen
 * saver can close. */
static BOOL may_close(HWND hwnd) {
  BOOL ok;
  if (!password_on())
    return TRUE;
  ShowCursor(TRUE);
  ok = DialogBox(hMainInstance, MAKEINTRESOURCE(DLG_ENTERPASSWORD), hwnd,
                 (DLGPROC)DlgGetPassword) == TRUE;
  ShowCursor(FALSE);
  return ok;
}

/* The default processing of the screen saver window. The program's
 * ScreenSaverProc sends it the messages that it does not use. */
LRESULT WINAPI DefScreenSaverProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
  case WM_CREATE:
    have_pos = FALSE;
    closing = FALSE;
    return 0;
  case WM_SETCURSOR:
    SetCursor(NULL);
    return TRUE;
  case WM_NCACTIVATE:
    if (!wp)
      return FALSE;
    break;
  case WM_ACTIVATEAPP:
    if (!wp && !closing)
      PostMessage(hwnd, WM_CLOSE, 0, 0L);
    break;
  case WM_MOUSEMOVE: {
    POINT p;
    GetCursorPos(&p);
    if (!have_pos) {
      start_pos = p;
      have_pos = TRUE;
    } else if (p.x != start_pos.x || p.y != start_pos.y) {
      PostMessage(hwnd, WM_CLOSE, 0, 0L);
    }
    return 0;
  }
  case WM_LBUTTONDOWN:
  case WM_MBUTTONDOWN:
  case WM_RBUTTONDOWN:
  case WM_KEYDOWN:
  case WM_SYSKEYDOWN:
    PostMessage(hwnd, WM_CLOSE, 0, 0L);
    return 0;
  case WM_SYSCOMMAND:
    if ((wp & 0xFFF0) == SC_SCREENSAVE || (wp & 0xFFF0) == SC_CLOSE)
      return FALSE;
    break;
  case WM_CLOSE:
    if (closing)
      return 0;
    closing = TRUE;
    if (may_close(hwnd)) {
      DestroyWindow(hwnd);
    } else {
      closing = FALSE;
      have_pos = FALSE;
    }
    return 0;
  case WM_DESTROY:
    PostQuitMessage(0);
    return 0;
  }
  return DefWindowProc(hwnd, msg, wp, lp);
}

/* Shows the screen saver window until it closes. */
static int run_saver(HINSTANCE prev) {
  MSG msg;
  if (!prev) {
    WNDCLASS wc;
    wc.style = CS_DBLCLKS | CS_SAVEBITS;
    wc.lpfnWndProc = (WNDPROC)ScreenSaverProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hMainInstance;
    wc.hIcon = LoadIcon(hMainInstance, MAKEINTRESOURCE(ID_APP));
    wc.hCursor = NULL;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = class_name;
    if (!RegisterClass(&wc))
      return 1;
  }
  hMainWindow = CreateWindowEx(
      WS_EX_TOPMOST, class_name, szName, WS_POPUP | WS_VISIBLE, 0, 0,
      GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), NULL,
      NULL, hMainInstance, NULL);
  if (!hMainWindow)
    return 1;
  ShowCursor(FALSE);
  while (GetMessage(&msg, NULL, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  ShowCursor(TRUE);
  return (int)msg.wParam;
}

/* Shows the configuration dialog of the program. */
static int run_config(void) {
  HOOKPROC hook = (HOOKPROC)HelpMessageFilterHookFunction;
  if (!RegisterDialogClasses(hMainInstance))
    return 1;
  fpMessageFilter = hook;
  help_hook = SetWindowsHookEx(WH_MSGFILTER, hook, hMainInstance,
                               GetCurrentTask());
  DialogBox(hMainInstance, MAKEINTRESOURCE(DLG_SCRNSAVECONFIGURE), NULL,
            (DLGPROC)ScreenSaverConfigureDialog);
  if (help_hook)
    UnhookWindowsHookEx(help_hook);
  help_hook = NULL;
  return 0;
}

/* The entry point: loads the strings, then shows the screen saver ("/s")
 * or the configuration dialog (any other command line). */
int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show) {
  LPSTR p;
  (void)show;
  hMainInstance = inst;
  load(idsAppName, szName, sizeof szName, "Screen Saver");
  load(idsIsPassword, szIsPassword, sizeof szIsPassword, "PWProtected");
  load(idsIniFile, szIniFile, sizeof szIniFile, "CONTROL.INI");
  load(idsScreenSaver, szScreenSaver, sizeof szScreenSaver, "ScreenSaver");
  load(idsPassword, szPassword, sizeof szPassword, "Password");
  load(idsDifferentPW, szDifferentPW, sizeof szDifferentPW,
       "The new passwords are not the same.");
  load(idsChangePW, szChangePW, sizeof szChangePW, "Change Password");
  load(idsBadOldPW, szBadOldPW, sizeof szBadOldPW,
       "The old password is not correct.");
  load(idsHelpFile, szHelpFile, sizeof szHelpFile, "CONTROL.HLP");
  load(idsNoHelpMemory, szNoHelpMemory, sizeof szNoHelpMemory,
       "There is not enough memory for Help.");
  MyHelpMessage = RegisterWindowMessage("SCRNSAVE_HELP");
  for (p = cmd; *p == ' ' || *p == '\t'; p++)
    ;
  if ((p[0] == '/' || p[0] == '-') && (p[1] == 's' || p[1] == 'S'))
    return run_saver(prev);
  return run_config();
}
