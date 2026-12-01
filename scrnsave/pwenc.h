/* pwenc.h: the CONTROL.INI password encoding of the screen saver library.
 * Written for clang-retro; Apache-2.0 WITH LLVM-exception, see the
 * win16-sdk LICENSE.
 *
 * scrnsave.c includes this file. tests/pwenc-test.c also includes it, on
 * the host, to check the encoding. The file needs BYTE, BOOL, TRUE, FALSE,
 * FAR and lstrlen. Refer to docs/libraries.md. */
#ifndef SCRNSAVE_PWENC_H
#define SCRNSAVE_PWENC_H

/* Changes the character at P with the key X. The new value is *P XOR X.
 * If the new value is a control character, a space, a character from 7Fh
 * to 90h or from 93h to 9Fh, or '[', ']' or '=', the character does not
 * change. Thus, the result can always go in an INI file. Returns TRUE when
 * the character changes. */
static BOOL twiddle(char FAR *p, int x) {
  BYTE n = (BYTE)((BYTE)*p ^ (BYTE)x);
  if (n <= 0x20 || (n >= 0x7F && n <= 0x90) || (n >= 0x93 && n <= 0x9F) ||
      n == '[' || n == ']' || n == '=')
    return FALSE;
  *p = (char)n;
  return TRUE;
}

/* Encodes the text S in place, as Windows 3.1 does. The function makes
 * two passes (one pass for a text of one character). The first pass goes
 * from the start to the end, and the second pass goes from the end to the
 * start. In each pass, the first character gets the keys LEN and 2Ah. Each
 * other character gets the keys LEN, its index and the character before
 * it in the pass, which is already encoded. */
static void encode(char FAR *s) {
  int len = lstrlen(s);
  int passes = len < 2 ? len : 2;
  int pass, i;
  for (pass = 0; pass < passes; pass++) {
    int step = pass == 0 ? 1 : -1;
    int first = pass == 0 ? 0 : len - 1;
    for (i = first; i >= 0 && i < len; i += step) {
      char c = s[i];
      twiddle(&c, len);
      if (i == first) {
        twiddle(&c, 0x2A);
      } else {
        twiddle(&c, i);
        twiddle(&c, (signed char)s[i - step]);
      }
      s[i] = c;
    }
  }
}

#endif
