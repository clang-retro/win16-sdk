/* custcntl.h: custom controls for the Dialog Editor (Windows 3.1 SDK). A
 * DLL with a custom control exports the functions at the ordinals below,
 * which the Dialog Editor calls to show and edit the control. Written for
 * clang-retro from the published API; Apache-2.0 WITH LLVM-exception, see
 * the win16-sdk LICENSE. */
#ifndef _CUSTCNTL_H
#define _CUSTCNTL_H
#define _INC_CUSTCNTL

#include <windows.h>

#pragma pack(push, 1)

#ifdef __cplusplus
extern "C" {
#endif

/* The ordinals of the functions that the DLL exports: <Class>Info,
 * <Class>Style and <Class>Flags. */
#define CCINFOORD 2
#define CCSTYLEORD 3
#define CCFLAGSORD 4

/* Sizes. */
#define CTLTYPES 12
#define CTLDESCR 22
#define CTLCLASS 20
#define CTLTITLE 94

#ifndef RC_INVOKED
/* The style of one control: <Class>Style gets it from the Dialog Editor
 * and changes it. */
typedef struct tagCTLSTYLE {
  UINT wX;
  UINT wY;
  UINT wCx;
  UINT wCy;
  UINT wId;
  DWORD dwStyle;
  char szClass[CTLCLASS];
  char szTitle[CTLTITLE];
} CTLSTYLE;
typedef CTLSTYLE *PCTLSTYLE;
typedef CTLSTYLE FAR *LPCTLSTYLE;

/* One variant of the control, as the Dialog Editor shows it in its
 * list. */
typedef struct tagCTLTYPE {
  UINT wType;
  UINT wWidth;
  UINT wHeight;
  DWORD dwStyle;
  char szDescr[CTLDESCR];
} CTLTYPE;

/* What <Class>Info returns (in global memory): the class and its
 * variants. */
typedef struct tagCTLINFO {
  UINT wVersion;
  UINT wCtlTypes;
  char szClass[CTLCLASS];
  char szTitle[CTLTITLE];
  char szReserved[10];
  CTLTYPE Type[CTLTYPES];
} CTLINFO;
typedef CTLINFO *PCTLINFO;
typedef CTLINFO FAR *LPCTLINFO;

/* The Dialog Editor's functions for the ID of a control, given to
 * <Class>Style: a string to an ID, and an ID to a string. */
#ifdef STRICT
typedef DWORD(CALLBACK *LPFNSTRTOID)(LPCSTR);
#else
typedef DWORD(CALLBACK *LPFNSTRTOID)(LPSTR);
#endif
typedef UINT(CALLBACK *LPFNIDTOSTR)(UINT, LPSTR, UINT);
#endif /* RC_INVOKED */

#ifdef __cplusplus
}
#endif

#pragma pack(pop)

#endif /* _CUSTCNTL_H */
