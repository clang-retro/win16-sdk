/* winmem32.h: 32-bit memory for 16-bit programs in protected mode
 * (WINMEM32.DLL, Windows 3.0 and 3.1). Include windows.h first. Written
 * for clang-retro from the published API; Apache-2.0 WITH LLVM-exception,
 * see the win16-sdk LICENSE. */
#ifndef _WINMEM32_H
#define _WINMEM32_H
#define _INC_WINMEM32

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The functions return 0 when they succeed, or one of these error codes. */
#define WM32_Invalid_Func 1
#define WM32_Invalid_Flags 2
#define WM32_Invalid_Arg 3
#define WM32_Insufficient_Sels 4
#define WM32_Insufficient_Mem 5

#if WINVER >= 0x030A && !defined(RC_INVOKED)
WORD WINAPI GetWinMem32Version(void);
WORD WINAPI Global32Alloc(DWORD, LPWORD, DWORD, WORD);
WORD WINAPI Global32Realloc(WORD, DWORD, WORD);
WORD WINAPI Global32Free(WORD, WORD);
WORD WINAPI Global16PointerAlloc(WORD, DWORD, LPDWORD, DWORD, WORD);
WORD WINAPI Global16PointerFree(WORD, DWORD, WORD);
WORD WINAPI Global32CodeAlias(WORD, LPWORD, WORD);
WORD WINAPI Global32CodeAliasFree(WORD, WORD, WORD);
#endif

#ifdef __cplusplus
}
#endif

#endif /* _WINMEM32_H */
