/* penwoem.h: the interface of a handwriting recognizer DLL for Pen
 * Windows 1.0 (Windows 3.1 SDK). PENWIN.DLL calls these functions, which
 * the recognizer exports. Include penwin.h first. Written for clang-retro
 * from the published API; Apache-2.0 WITH LLVM-exception, see the
 * win16-sdk LICENSE. */
#ifndef _PENWOEM_H
#define _PENWOEM_H
#define _INC_PENWOEM

#include <penwin.h>

#pragma pack(push, 1)

#ifdef __cplusplus
extern "C" {
#endif

/* The subfunctions of ConfigRecognizer. */
#define WCR_RECOGNAME 0
#define WCR_QUERY 1
#define WCR_CONFIGDIALOG 2
#define WCR_DEFAULT 3
#define WCR_RCCHANGE 4
#define WCR_VERSION 5
#define WCR_TRAIN 6
#define WCR_TRAINSAVE 7
#define WCR_TRAINMAX 8
#define WCR_TRAINDIRTY 9
#define WCR_TRAINCUSTOM 10
#define WCR_QUERYLANGUAGE 11
#define WCR_USERCHANGE 12
#define WCR_PRIVATE 1024

/* WCR_USERCHANGE: the user is removed. */
#define CRUC_REMOVE 1

/* WCR_TRAIN: the kinds of training that the recognizer can do. */
#define TRAIN_NONE 0x0000
#define TRAIN_DEFAULT 0x0001
#define TRAIN_CUSTOM 0x0002
#define TRAIN_BOTH (TRAIN_DEFAULT | TRAIN_CUSTOM)

/* WCR_TRAINSAVE: keep or discard the training. */
#define TRAIN_SAVE 0
#define TRAIN_REVERT 1

#ifndef RC_INVOKED
/* The function that gets the results of the recognizer. */
typedef int(CALLBACK *LPFUNCRESULTS)(LPRCRESULT, REC);

UINT WINAPI ConfigRecognizer(UINT, WPARAM, LPARAM);
BOOL WINAPI InitRecognizer(LPRC);
VOID WINAPI CloseRecognizer(VOID);
REC WINAPI RecognizeInternal(LPRC, LPFUNCRESULTS);
REC WINAPI RecognizeDataInternal(LPRC, HPENDATA, LPFUNCRESULTS);
BOOL WINAPI TrainInkInternal(LPRC, HPENDATA, LPSYV);
BOOL WINAPI TrainContextInternal(LPRCRESULT, LPSYE, int, LPSYC, int);
#endif

#ifdef __cplusplus
}
#endif

#pragma pack(pop)

#endif /* _PENWOEM_H */
