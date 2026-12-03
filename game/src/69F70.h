#ifndef _69F70_H_
#define _69F70_H_

#include "global.h"
#include "6AA80.h" // PORT: unk_D_8009DF70


typedef struct SceneConfig69900 { s32 words[4]; } SceneConfig69900;

typedef unk_D_8009DF70 SceneContext69900; // PORT: the battle-setup context (was an N64-offset view)


/* Function prototypes */
void func_80069370(void);
s32 func_800697B8(void);
void func_80069868(void);
void func_80069900(void);


s32 func_80069750(s32 arg0);

#endif // _69F70_H_
