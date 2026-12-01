/* profile.c: the functions of the Windows Profiler (the code part of the
 * SDK's LIBW.LIB). Written for clang-retro; Apache-2.0 WITH
 * LLVM-exception, see the win16-sdk LICENSE.
 *
 * Each function calls the profiler (VPROD.386) through INT 2Fh, with AH
 * 45h and the function number in AL. Without the profiler the calls do
 * nothing, and ProfInsChk returns 0. */
#include <windows.h>

/* Calls INT 2Fh with AX = 0x4500 + FN, BX = B and CX = C. Returns AX. */
static UINT prof_call(UINT fn, UINT b, UINT c) {
  UINT ax = 0x4500 | fn;
  __asm__ volatile("int $0x2f" : "+a"(ax), "+b"(b), "+c"(c) : : "dx", "memory");
  return ax;
}

/* Returns 0 when the profiler is not loaded, 1 in standard mode and 2 in
 * 386 enhanced mode. */
int WINAPI ProfInsChk(void) { return (int)(prof_call(0, 0, 0) & 0xFF); }

/* Sets the size of the sample buffer (in KB) and the number of samples to
 * write to disk. */
void WINAPI ProfSetup(int nBufferSize, int nSamples) {
  prof_call(1, (UINT)nBufferSize, (UINT)nSamples);
}

/* Sets the sampling rate for standard mode and for 386 enhanced mode. */
void WINAPI ProfSampRate(int nRate286, int nRate386) {
  prof_call(2, (UINT)nRate286, (UINT)nRate386);
}

/* Starts sampling. */
void WINAPI ProfStart(void) { prof_call(3, 0, 0); }

/* Stops sampling. */
void WINAPI ProfStop(void) { prof_call(4, 0, 0); }

/* Discards the samples in the buffer. */
void WINAPI ProfClear(void) { prof_call(5, 0, 0); }

/* Writes the samples in the buffer to disk. */
void WINAPI ProfFlush(void) { prof_call(6, 0, 0); }

/* Stops sampling, writes the samples to disk and stops the profiler. */
void WINAPI ProfFinish(void) { prof_call(7, 0, 0); }
