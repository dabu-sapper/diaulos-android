#ifndef _FRAGMENT38_H_
#define _FRAGMENT38_H_

#include "global.h"
#include "fragment30_globals.h"

typedef struct ModelPreviewState ModelPreviewState;

// PORT: LabPCTextMask and LabPCTextList moved to fragment30_globals.h (func_88002AA8 fills them).

typedef struct LabPCControllerMovePane {
    u8 *window;
    s16 x, y;
    u8 *pokemon;
    s16 selected;
    u8 count, unk_0F;
    s32 state;
} LabPCControllerMovePane;

typedef struct LabPCMoveNameColor {
    u8 red;
    u8 green;
    u8 blue;
} LabPCMoveNameColor;

typedef struct LabPCMessageDialog {
    u8 *window;
    LabPCTextList layout;
    u8 *text;
    s8 title[512];
    s32 *done;
    s32 *cancel;
    void (*callback)(void);
} LabPCMessageDialog;

/* Function prototypes */
u8 * fragment38_main(void);
void LabPC_InitEvolutionView(void);
void func_88900494(void);
s32 func_889004C4(void);
void func_8890055C(void);
void func_88900638(void);
void func_88900754(void);
void func_8890077C(void);
void LabPC_HandleChoiceInput(void);
void func_88900ADC(void);
void func_88900C54(void);
void LabPC_HandleMovePaneInput(void);
void func_88900D8C(void);
void func_88900DB4(void);
void func_88900EE4(void);
void func_88900F54(void);
void func_88901A24(void);
s32 func_88902B70(u8 *arg0);
s32 LabPC_FindLevelUpEvolution(u8 *pokemon, s32 use_clock);
u8 func_88903084(u8 arg0);
u8 LabPC_FindFireStoneEvolution(u8 species);
u8 func_8890311C(u8 arg0);
u8 LabPC_FindWaterStoneEvolution(u8 species);
u8 LabPC_FindLeafStoneEvolution(u8 species);
u8 func_889031EC(u8 arg0);
s32 func_88903220(u8 *arg0, s8 arg1);
void func_889033A0(void *arg0);
void LabPC_DrawSelectableTextList(void *parent, LabPCTextList *list);
void LabPC_DrawMoveDetails(LabPCControllerMovePane *pane);
void func_88903B00(void);
void LabPC_CloseMessageDialog(void);
void func_88903BB4(void);
void func_88903C28(void);


s32 func_88900528(s32 arg0);
void LabPC_OpenChoiceWindow(s32 mode);
void func_88902624(s32 mode, u8 *pokemon, s8 level);
s32 func_88902BA0(void *arg0, u8 arg1);
char * LabPC_FormatColoredMoveName(char *output, u8 move);
s32 func_88902CF0(void *arg0, u8 *arg1, s8 arg2);
s32 func_88902E4C(u8 **cursor, u8 *pokemon, s8 slot);
void LabPC_OpenMessageDialog(s8 *title,s16 x,s16 y,s32 style,u8 red,u8 green,u8 blue,u8 delay,u8 kind,s32 *done,s32 *cancel,s32 *extra,void (*callback)(void));

/* Trade evolution / move view state behind D_88904190 (LabPC_InitEvolutionView allocates it).
 * 0x15C bytes on the N64; PORT: host layout (pointer fields are 8 bytes), N64 offsets in comments. */
typedef struct LabPCChoiceDialog {
    /* 0x00 */ u8 *window;
    /* 0x04 */ LabPCTextList layout;
    /* 0x38 */ u8 *strings[2];
    /* 0x40 */ s32 result;
} LabPCChoiceDialog;
typedef struct unk_D_88904190 {
    /* 0x000 */ u8 *unk_00;
    /* 0x004 */ LabPCChoiceDialog choice;
    /* 0x048 */ LabPCControllerMovePane pane;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ ModelPreviewState *unk_60;
    /* 0x064 */ u8 *unk_64;
    /* 0x068 */ u8 *unk_68;
    /* 0x06C */ s8 unk_6C[0x20];
    /* 0x08C */ s8 unk_8C[0x0E];
    /* 0x09A */ char unk_9A[0x80];
    /* 0x11A */ s8 unk_11A;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128;
    /* 0x129 */ u8 unk_129;
    /* 0x12A */ u8 unk_12A;
    /* 0x12B */ u8 unk_12B;
    /* 0x12C */ u8 unk_12C;
    /* 0x12D */ s8 unk_12D;
    /* 0x12E */ s8 unk_12E;
    /* 0x130 */ void (*unk_130)(void);
    /* 0x134 */ u8 unk_134;
    /* 0x135 */ s8 unk_135;
    /* 0x138 */ u8 *unk_138;
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ u8 unk_13D;
    /* 0x13E */ s16 unk_13E;
    /* 0x140 */ s8 unk_140;
    /* 0x142 */ s16 unk_142;
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ s16 unk_146;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ s16 unk_150;
    /* 0x152 */ s16 unk_152;
    /* 0x154 */ s16 unk_154;
    /* 0x156 */ s16 unk_156;
    /* 0x158 */ s16 unk_158;
    /* 0x15A */ s16 unk_15A;
} unk_D_88904190;
extern unk_D_88904190 *D_88904190;

#endif // _FRAGMENT38_H_
