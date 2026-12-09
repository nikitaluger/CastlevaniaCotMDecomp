/* identical to sub_08081F10 (matched), with its names changed by decompdecomp */
extern u16 D_03000830[];
extern u32 D_08671BB0[];

struct S_02025FF0 { u8 _[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;

s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void startScriptStep(void *, void *, u32);

typedef struct Rec_sub_08081F10_newActor {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x18];
    u32 m1C;
} Rec_sub_08081F10_newActor;
void sub_08080E00(u8 *a0)
{
    void **handlerTable;
    Rec_sub_08081F10_newActor *newActor;
    u8 *ctx;
    u32 opcode;

    if (allocWorkSlot(a0, 0, 0x68, 3) == 0) {
        ((void (*)(u8 *))*(u32 *)(a0 + 0x24))(a0);
        return;
    }
    newActor = allocSpriteObject();
    if (newActor == NULL) {
        cleanupFailedEffectSpawn(a0);
        return;
    }
    *(u32 *)(a0 + 0x38) = (u32)newActor;
    newActor->m1C = 0x80000004;
    newActor->m2 |= 0x400;
    *(u16 *)newActor = gMainWorkspace.w;
    D_03000830[3] = 0x1000;
    (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] = 0;
    handlerTable = (void **)D_08671BB0;
    ctx = a0 + 0x18;
    startScriptStep(ctx, a0 + 0x22, *handlerTable);
    (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] = (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] + 1;
    opcode = *(u8 *)(ctx + ((*(s16 *)(a0 + 0x22)) << 1));
    ((void (*)(u8 *))(((u32 *)*(u32 *)(a0 + 0x14))[opcode]))(a0);
}
