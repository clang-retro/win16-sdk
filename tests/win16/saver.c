/* A screen saver made with scrnsave.lib. The test only builds it: the
 * screen saver window needs a user to close it. */
#include <windows.h>
#include <scrnsave.h>

/* Inverts a square of the window at each timer tick. */
LRESULT WINAPI ScreenSaverProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  if (msg == WM_CREATE) {
    SetTimer(hwnd, 1, 100, NULL);
  } else if (msg == WM_TIMER) {
    HDC dc = GetDC(hwnd);
    PatBlt(dc, 0, 0, 32, 32, DSTINVERT);
    ReleaseDC(hwnd, dc);
    return 0;
  } else if (msg == WM_DESTROY) {
    KillTimer(hwnd, 1);
  }
  return DefScreenSaverProc(hwnd, msg, wp, lp);
}

/* The configuration dialog: it can change the password. */
BOOL WINAPI ScreenSaverConfigureDialog(HWND dlg, UINT msg, WPARAM wp,
                                       LPARAM lp) {
  (void)lp;
  if (msg == WM_INITDIALOG)
    return TRUE;
  if (msg == WM_COMMAND && wp == IDOK) {
    DialogBox(hMainInstance, MAKEINTRESOURCE(DLG_CHANGEPASSWORD), dlg,
              (DLGPROC)DlgChangePassword);
    EndDialog(dlg, TRUE);
    return TRUE;
  }
  if (msg == WM_COMMAND && wp == IDCANCEL) {
    EndDialog(dlg, FALSE);
    return TRUE;
  }
  return FALSE;
}

/* The saver has no dialog classes of its own. */
BOOL __cdecl RegisterDialogClasses(HINSTANCE inst) {
  (void)inst;
  return TRUE;
}
