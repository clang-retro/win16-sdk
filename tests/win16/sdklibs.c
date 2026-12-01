/* Functions that the completeness work added: the global atoms, MulDiv,
 * and GetWindowsDir and GetSystemDir of ver.lib. Linked with ver.lib. */
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <ver.h>

static int failures;
#define CHECK(c)                                                               \
  do {                                                                         \
    if (!(c)) {                                                                \
      printf("FAIL line %d: %s\n", __LINE__, #c);                              \
      failures++;                                                              \
    }                                                                          \
  } while (0)

/* Runs the checks and prints ALL PASSED when each one passes. */
int main(void) {
  char a[144], b[144];
  ATOM atom;

  /* MulDiv rounds the 32-bit result. */
  CHECK(MulDiv(10, 20, 3) == 67);
  CHECK(MulDiv(30000, 30000, 30000) == 30000);

  /* The global atom table. */
  atom = GlobalAddAtom("clang-retro sdklibs");
  CHECK(atom != 0);
  CHECK(GlobalFindAtom("clang-retro sdklibs") == atom);
  CHECK(GlobalGetAtomName(atom, a, sizeof a) == 19);
  CHECK(strcmp(a, "clang-retro sdklibs") == 0);
  CHECK(GlobalDeleteAtom(atom) == 0);

  /* ver.lib gives the directories that KERNEL gives. */
  CHECK(GetWindowsDir("", a, sizeof a) == GetWindowsDirectory(b, sizeof b));
  CHECK(strcmp(a, b) == 0);
  CHECK(GetSystemDir("", a, sizeof a) == GetSystemDirectory(b, sizeof b));
  CHECK(strcmp(a, b) == 0);

  if (failures == 0)
    printf("ALL PASSED\n");
  return failures;
}
