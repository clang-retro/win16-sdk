/* lzdos.h: the old name of lzexpand.h (Windows 3.1 SDK). It defines LIB,
 * then includes lzexpand.h. This SDK has no static LZ library for DOS
 * programs: the functions are in LZEXPAND.DLL. Written for clang-retro;
 * Apache-2.0 WITH LLVM-exception, see the win16-sdk LICENSE. */
#ifndef LIB
#define LIB
#endif
#include <lzexpand.h>
