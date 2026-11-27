#include "global.h"


#ifdef VERSION_US
#define ALIGN16(val) (((val) + 0xFu) & ~0xFu)
typedef struct S1_UnkStruct80001380 S1_UnkStruct80001380;
struct S1_UnkStruct80001380 {
    OSMesg mesg;
    OSMesgQueue queue;
    u16 state;
    u16 notifyFlag;
    OSTask task;
    char unk60[0x8];
};

// PORT: the display worker's state. On the N64 it is one bss block that the decomp reaches as offsets from leoDiskID
// (0x800AA9E0) plus names at fixed addresses inside it (D_800AB3C0 = leoDiskID + 0x9E0 and so on); here it is a host
// struct, in the N64 order, with host types (the thread, message queues and pointers are larger on the host).
typedef struct DisplayWorker {
    /* 0x000 */ OSThread thread;
    /* 0x1B0 */ OSMesg msgs[4];
    /* 0x1C0 */ OSMesgQueue queue; // validCount was read as leoDiskID + 0x1C8
    /* 0x1D8 */ void *nextClient;
    /* 0x1DC */ s32 eventFilter;
    /* 0x1E0 */ u8 stack[0x800];
    /* 0x9E0 */ struct FramebufferInfo *fb; // D_800AB3C0
    /* 0x9E4 */ OSMesg requestMsg;          // D_800AB3C4
    /* 0x9E8 */ OSMesg doneMsg;             // D_800AB3C8
    /* 0x9EC */ OSMesgQueue requestQueue;   // D_800AB3CC
    /* 0xA04 */ OSMesgQueue doneQueue;      // D_800AB3E4
    /* 0xA1C */ u8 padA1C[4];
    /* 0xA20 */ S1_UnkStruct80001380 task; // D_800AB400 (its queue's validCount was read as leoDiskID + 0xA2C)
    /* 0xA88 */ u16 unkA88;
    /* 0xA8A */ u8 busy;
    /* 0xA8B */ u8 retraces; // D_800AB46B
    /* 0xA8C */ f32 yScale;  // D_800AB46C
    /* 0xA90 */ DisplayFrameRequest cur;     // D_800AB470
    /* 0xAA0 */ DisplayFrameRequest pending; // D_800AB480
    /* 0xAB0 */ DisplayFrameRequest applied; // D_800AB490 (D_800AB49C is its frame id)
} DisplayWorker;
static DisplayWorker sDisplayWorker;
#define DW sDisplayWorker
typedef unsigned int S1_uintptr_t;
extern u64 D_800AB4A0[0x100 / sizeof(u64)];
extern u64 D_800A63D0[];
extern u64 D_800A7A00[];
extern u64 D_800AB5A0[0x1];
extern u64 D_800AB9A8[0x1];
extern u64 D_800AC5B0[0x1];
extern u64 D_800CC5B0[];
void DisplayTask_Initialize(S1_UnkStruct80001380* arg0) {
    arg0->task.t.type = M_GFXTASK;
    arg0->task.t.flags = 0;
    arg0->task.t.ucode_boot = D_800AB4A0;
    arg0->task.t.ucode_boot_size = 0x100;
    arg0->task.t.ucode = D_800A63D0;
    arg0->task.t.ucode_data = D_800A7A00;
    arg0->task.t.ucode_size = 0x1000;
    arg0->task.t.ucode_data_size = 0x800;
    arg0->task.t.dram_stack = (void*)ALIGN16((S1_uintptr_t)D_800AB5A0);
    arg0->task.t.dram_stack_size = 0x400;
    arg0->task.t.yield_data_ptr = (void*)ALIGN16((S1_uintptr_t)D_800AB9A8);
    arg0->task.t.yield_data_size = 0xC00;
    arg0->task.t.output_buff = (D_800AC5B0);
    arg0->task.t.output_buff_size = D_800CC5B0;
    osCreateMesgQueue(&arg0->queue, &arg0->mesg, 1);
}
#endif

#ifdef VERSION_US

extern void Sched_SubmitTask(void *, s32);
void func_80001684(void *arg0, void *arg1, s32 arg2) {
    // PORT: the task's data_ptr and data_size (task + 0x50 / 0x54 on the N64) from the request's display list
    ((S1_UnkStruct80001380 *)arg0)->task.t.data_ptr = ((DisplayFrameRequest *)arg1)->dl;
    ((S1_UnkStruct80001380 *)arg0)->task.t.data_size = ((DisplayFrameRequest *)arg1)->dlSize;
    Sched_SubmitTask(arg0, arg2);
}
#endif

#ifdef VERSION_US

extern s32 osTvType;
extern u8 D_800871D4[];
extern OSViMode osViModeTable[];
extern f32 D_800A17F0;

void Vi_SelectMode(s8 arg0, s8 arg1) {
    s32 index;
    if (osTvType == 2) {
        index = (arg0 << 1) + arg1 + 8;
    } else {
        index = (arg0 << 1) + arg1 + 4;
    }
    osViSetMode(&osViModeTable[D_800871D4[index]]);
    osViSetSpecialFeatures(0x40);
    osViSetSpecialFeatures(2);
    osViSetSpecialFeatures(0x10);
    if (osTvType == 0) {
        DW.yScale = D_800A17F0;
        osViSetYScale(DW.yScale);
    }
}
#endif

#ifdef VERSION_US

void func_8000177C(u8 *arg0) {
    if (arg0 == NULL) {
        DW.cur.dl = 0;
        DW.cur.dlSize = 0;
        DW.cur.c = 0;
        DW.cur.b[1] = DW.pending.b[1];
        DW.cur.b[2] = DW.pending.b[2];
        DW.cur.b[0] = DW.pending.b[0];
    } else {
        DW.cur.b[1] = arg0[1];
        DW.cur.b[2] = arg0[2];
        DW.cur.b[0] = arg0[0];
        DW.cur.dl = ((DisplayFrameRequest *)arg0)->dl;
        DW.cur.dlSize = ((DisplayFrameRequest *)arg0)->dlSize;
        DW.cur.c = ((DisplayFrameRequest *)arg0)->c;
        DW.cur.b[3] = arg0[3];
    }
}
#endif

#ifdef VERSION_US

typedef struct FramebufferInfo {
    u8 padding00[4];
    u16 unk4;
    u8 padding06[2];
    void *unk8;
} FramebufferInfo;

typedef struct ProvisionalContext {
    u8 padding000[0x1C8];
    s32 unk1C8;

    u8 padding1CC[0x814];
    FramebufferInfo *unk9E0;

    u8 padding9E4[0xA8];
    f32 unkA8C;

    u8 paddingA90[3];
    u8 unkA93;
    s32 unkA94;

    u8 paddingA98[4];
    s32 unkA9C;

    u8 unkAA0;
    u8 unkAA1;
    u8 unkAA2;
    u8 paddingAA3;
    s32 unkAA4;

    u8 paddingAA8[4];
    FramebufferInfo *unkAAC;

    u8 unkAB0;
    u8 unkAB1;
    u8 unkAB2;
    u8 unkAB3;

    u8 paddingAB4[8];
    s32 unkABC;
} ProvisionalContext;

typedef struct FourWords {
    u32 word0;
    u32 word4;
    u32 word8;
    u32 wordC;
} FourWords;

extern s32 D_800871D0;
extern void func_80004BEC(void *);
extern s32 func_80004F34(void *);
extern s32 Sched_TryReceiveClientQueue(void *);
extern void func_80009EB4(void *, u16, s32);
extern void profiler_log_worker_time(s32);
extern s32 Display_GetFramebufferClearColor(void);

/* A local `ctx` variable holding this cast (computed once) makes IDO
 * spill/rematerialize the pointer across calls instead of keeping it live
 * in one register the way retail does. A macro that re-expands the same
 * cast expression at every use site gets IDO to treat it the same way
 * retail's compiler did. */
#define ctx (&DW)

s32 func_800017F8(void) {
    s32 index;
    s32 retraceCount;
    s32 pendingStateCopied;

    retraceCount = 0;
    pendingStateCopied = 0;

    if (ctx->pending.dl != NULL) {
        func_80004BEC(&DW.task);
    }

    if ((ctx->cur.dl != 0) &&
        (ctx->applied.c != ctx->cur.c) &&
        (ctx->applied.b[3] != ctx->cur.b[3])) {
        func_80001684(&DW.task, &DW.cur, 1);
        pendingStateCopied = 1;
    }

    for (index = 1; index < (s32)ctx->applied.b[0]; index++) {
        if (func_80004F34(ctx) == 0x56545245) {
            retraceCount++;
        }
    }

    if (ctx->queue.validCount > 0) {
        do {
            if (Sched_TryReceiveClientQueue(ctx) == 0x56545245) {
                retraceCount++;
            }
        } while (ctx->queue.validCount > 0);
    }

    if (ctx->pending.c != 0) {
        osViSwapBuffer(((FramebufferInfo *)ctx->pending.c)->unk8);
        osViRepeatLine(0);

        if ((ctx->pending.b[1] != ctx->applied.b[1]) ||
            (ctx->pending.b[2] != ctx->applied.b[2])) {
            Vi_SelectMode((s8)ctx->pending.b[1], (s8)ctx->pending.b[2]);
        }

        if (D_800871D0 != 0) {
            osViBlack(1);
            osViSetYScale(1.0f);
        } else {
            osViBlack(0);
            osViSetYScale(ctx->yScale);
        }

        func_80009EB4(((FramebufferInfo *)ctx->pending.c)->unk8, ((FramebufferInfo *)ctx->pending.c)->unk4, 0x10);
    } else {
        if (((Display_GetFramebufferClearColor() | 1) & 0xFFFF) != 1) {
            osViRepeatLine(1);
        } else {
            osViBlack(1);
            osViSetYScale(1.0f);
        }

        osViSwapBuffer(ctx->fb->unk8);

        if ((ctx->pending.b[1] != ctx->applied.b[1]) ||
            (ctx->pending.b[2] != ctx->applied.b[2])) {
            Vi_SelectMode((s8)ctx->pending.b[1], (s8)ctx->pending.b[2]);
        }
    }

    if ((pendingStateCopied == 0) && (ctx->cur.dl != 0)) {
        func_80001684(&DW.task, &DW.cur, 0);
    }

    DW.applied = DW.pending;
    DW.pending = DW.cur;

    profiler_log_worker_time(3);

    if (func_80004F34(ctx) == 0x56545245) {
        retraceCount++;
    }

    return retraceCount;
}

#undef ctx
#endif

#ifdef VERSION_US

extern s32 func_80004F34(void *);
extern s32 Sched_TryReceiveClientQueue(void *);

void DisplayWorker_DrainEvents(void) {
    func_80004F34(&DW);
    if (DW.queue.validCount > 0) {
        do {
            Sched_TryReceiveClientQueue(&DW);
        } while (DW.queue.validCount > 0);
    }
    func_80004F34(&DW);
}
#endif

extern void func_80001FA8(u8 *, u8, u8, u8, u8, void *, s32, uintptr_t);
extern void Sched_InitClientQueue(void *, s32, s32);
extern void func_80005568(void *);
extern u8 D_800CD020[];
extern void profiler_log_worker_time(s32);

void func_80001B20(UNUSED void *arg0) {
    OSMesg msg;

    __osSetFpcCsr(0x1000C01);
    func_80001FA8(DW.applied.b, 0, 1, 2, 0xFF, 0, 0, 0);
    func_80001FA8(DW.pending.b, 0, 1, 2, 0xFF, 0, 0, 0);
    Sched_InitClientQueue(&DW, 0, 4);
    func_80005568(&DW);
    DisplayTask_Initialize(&DW.task);

    while (1) {
        if (*(s16 *)(D_800CD020 + 0xA38) > 0) {
            DisplayWorker_DrainEvents();
        } else {
            profiler_log_worker_time(0);
            DW.busy = 1;
            osRecvMesg(&DW.requestQueue, &msg, 1);
            DW.busy = 0;
            profiler_log_worker_time(1);
            profiler_log_worker_time(2);
            func_8000177C(msg);
            DW.retraces = func_800017F8();
            osSendMesg(&DW.doneQueue, (OSMesg)0x444F4E45, 0);
        }
    }
}

void func_80001CA8(void) {
}

#ifdef VERSION_US

s32 func_80001CB0(arg0)
s32 arg0;
{
    s32 result = 0;
    if (arg0 == 1) {
        goto set_result;
    }
    if (arg0 != 2) {
        goto done;
    }
set_result:
    result = 1;
done:
    return result;
}
#endif

void func_80001CD4(void) {
}

#ifdef VERSION_US
s32 func_80001CDC(s32 arg0) { return func_80001CB0(arg0); }
#endif

#ifdef VERSION_US
extern s32 func_80001CDC(s32);
extern void func_80001B20(void *);
// PORT: func_800071A4 is declared in port_types.h
extern void Display_ClearFramebufferLine(u16);
extern void func_80003F74(u8 *, u8 *, u8 *, s32);
void Thread5_CreateThread(void) {
    OSThread *thread = &DW.thread;
    if (func_80001CDC(osTvType) == 0) {
        osViBlack(1);
        osViSetYScale(1.0f);
        while (1) {}
    }
    osCreateThread(thread, 5, func_80001B20, NULL, (void *)DW.stack + sizeof(DW.stack), 0x28);
    osStartThread(thread);
    osCreateMesgQueue(&DW.requestQueue, &DW.requestMsg, 1);
    osCreateMesgQueue(&DW.doneQueue, &DW.doneMsg, 1);
    DW.unkA88 = 0;
    DW.busy = 0;
    DW.retraces = 0;
    DW.yScale = 1.0f;
    DW.fb = func_800071A4(0, 2, 0x280, 1, 1);
    Display_ClearFramebufferLine(1);
    func_80003F74(D_800AB4A0, (u8 *)0xB0000B70, (u8 *)0xB0000C70, 0);
}
#endif

#ifdef VERSION_US
void Display_ClearFramebufferLine(u16 color) { s32 width = 640; u16 *buf = (u16 *)DW.fb->unk8; while (width-- > 0) { *buf++ = color; } osWritebackDCache(DW.fb->unk8, 0x500); }
#endif

#ifdef VERSION_US

s32 func_80001E70(void) {
    s32 result = 1;
    u16 *ptr = (u16 *)DW.fb->unk8;
    u16 expected = *ptr;
    s32 count = 0x27F;

    do {
        if (expected != *ptr++) {
            result = 0;
        }
    } while (count-- > 0);
    return result;
}
#endif

#ifdef VERSION_US
s32 Display_GetFramebufferClearColor(void) { u8 *ptr = (u8 *)DW.fb->unk8; return *(u16 *)ptr; }
#endif

#ifdef VERSION_US
extern void *osViGetCurrentFramebuffer(void);
s32 Display_IsCurrentFramebuffer(void) { s32 result = 0; if (osViGetCurrentFramebuffer() == DW.fb->unk8) result = 1; return result; }
#endif

#ifdef VERSION_US
void Display_WaitForCompletion(void) { osRecvMesg(&DW.doneQueue, NULL, OS_MESG_BLOCK); }
#endif

#ifdef VERSION_US

void Display_QueueFramebufferRequest(void *arg0) { // PORT: a request record (was s32)
    osSendMesg(&DW.requestQueue, (OSMesg)arg0, NULL);
}
#endif

#ifdef VERSION_US
void Display_WaitForFrames(s32 arg0) {
    while (arg0-- > 0) {
        Display_QueueFramebufferRequest(0);
        Display_WaitForCompletion();
    }
}
#endif

#ifdef VERSION_US
void func_80001FA8(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, void *arg5, s32 arg6, uintptr_t arg7) {
    DisplayFrameRequest *request = (DisplayFrameRequest *)arg0; // PORT: a host struct (the display list is a pointer)

    request->b[1] = arg1;
    request->b[2] = arg2;
    request->b[0] = arg3;
    request->b[3] = arg4;
    request->dl = arg5;
    request->dlSize = arg6;
    request->c = arg7;
}
#endif

#ifdef VERSION_US
s32 func_80001FE4(void) {
    return (s32)DW.applied.c;
}
#endif

#ifdef VERSION_US
s32 func_80001FF0(void) { extern s32 osTvType; return osTvType == 0 ? 0x32 : 0x3C; }
#endif

#ifdef VERSION_US
u8 func_80002014(void) {
    return DW.retraces;
}
#endif

#ifdef VERSION_US
void Display_ApplyPendingVideoMode(void) { Vi_SelectMode((s8)DW.applied.b[1], (s8)DW.applied.b[2]); }
#endif

#ifdef VERSION_US
s32 func_8000204C(void) { s32 ready = 1; if ((DW.pending.dl != NULL) != 0) ready = DW.task.queue.validCount > 0; return ready; }
#endif

#ifdef VERSION_US
extern s32 D_800871D0;
void Display_EnableBlackout(void) {
    D_800871D0 = 1;
}
#endif

#ifdef VERSION_US
void func_80002084(void) {
    D_800871D0 = 0;
}
#endif

#ifdef VERSION_US
extern f32 D_800AB46C;
f32 func_80002090(void) {
    return D_800AB46C;
}
#endif
