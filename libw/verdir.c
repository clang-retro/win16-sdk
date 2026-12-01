/* verdir.c: GetWindowsDir and GetSystemDir of ver.h (the code part of the
 * SDK's VER.LIB, for installation programs). Written for clang-retro;
 * Apache-2.0 WITH LLVM-exception, see the win16-sdk LICENSE.
 *
 * This version is for Windows programs: it asks Windows for the
 * directory and does not use szAppDir. */
#include <windows.h>
#include <ver.h>

/* Copies the Windows directory into lpBuffer (nSize bytes). Returns its
 * length, or the size that it needs when the buffer is too small. */
UINT WINAPI GetWindowsDir(LPCSTR szAppDir, LPSTR lpBuffer, int nSize) {
  (void)szAppDir;
  return GetWindowsDirectory(lpBuffer, (UINT)nSize);
}

/* Copies the Windows system directory into lpBuffer (nSize bytes).
 * Returns its length, or the size that it needs when the buffer is too
 * small. */
UINT WINAPI GetSystemDir(LPCSTR szAppDir, LPSTR lpBuffer, int nSize) {
  (void)szAppDir;
  return GetSystemDirectory(lpBuffer, (UINT)nSize);
}
