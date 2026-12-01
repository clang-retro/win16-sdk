/* colordlg.h: the control IDs of the Color common dialog (ChooseColor),
 * for a custom dialog template (Windows 3.1 SDK). Written for clang-retro
 * from the published API; Apache-2.0 WITH LLVM-exception, see the
 * win16-sdk LICENSE. */
#ifndef _COLORDLG_H
#define _COLORDLG_H
#define _INC_COLORDLG

/* The dialog template. */
#define DLG_COLOR 10

/* The controls. */
#define COLOR_HUESCROLL 700
#define COLOR_SATSCROLL 701
#define COLOR_LUMSCROLL 702
#define COLOR_HUE 703
#define COLOR_SAT 704
#define COLOR_LUM 705
#define COLOR_RED 706
#define COLOR_GREEN 707
#define COLOR_BLUE 708
#define COLOR_CURRENT 709
#define COLOR_RAINBOW 710
#define COLOR_SAVE 711
#define COLOR_ADD 712
#define COLOR_SOLID 713
#define COLOR_TUNE 714
#define COLOR_SCHEMES 715
#define COLOR_ELEMENT 716
#define COLOR_SAMPLES 717
#define COLOR_PALETTE 718
#define COLOR_MIX 719
#define COLOR_BOX1 720
#define COLOR_CUSTOM1 721
#define COLOR_HUEACCEL 723
#define COLOR_SATACCEL 724
#define COLOR_LUMACCEL 725
#define COLOR_REDACCEL 726
#define COLOR_GREENACCEL 727
#define COLOR_BLUEACCEL 728

/* The number of basic and custom colors in the dialog. */
#define NUM_BASIC_COLORS 48
#define NUM_CUSTOM_COLORS 16

#endif /* _COLORDLG_H */
