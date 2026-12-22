extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *);
extern s16 scalePercentSaturate16(u16, s32);
extern void startEffectTimer(void *, s32, void *);
extern s32 stepDelayTimer(void *, s32);
extern void _call_via_r1(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void releaseActorEffectParts(void);

struct ActorChildWorkspace {
    u8 _0[0x14EF];
    u8 frameFlag;
    u8 _1[0x1510 - 0x14F0];
    u8 parity;
    u8 _2[0x1728 - 0x1511];
    u32 kindA;
    u32 kindB;
};
extern struct ActorChildWorkspace gMainWorkspace;
extern u8 gGameStatus[];

struct ActorChildPart {
    u8 _0;
    u8 variant;
    u8 kind;
    u8 layer;
    u16 gfxIndex;
    u16 affine0, affine1, affine2, affine3, affine4;
    u32 sprite;
    u8 _14[2];
    u16 frame;
    u16 animStep;
};

struct ActorChildState {
    u8 _0[4];
    u32 kindB;
    u8 _1[0x18 - 0x08];
    u32 savedHandler;
    u8 _2[0x2C - 0x1C];
    struct ActorChildPart *part;
    u32 handleA, handleB, handleC, handleD;
    u32 extra40;
    u8 _44[8];
    u32 extra4C;
    u32 extra50;
    u32 extra54;
};

void sub_0807FE70(u8 *entity) {
  s32 wide_1;
    u8 *parent = *(u8 **)(entity + 0x6C);
    u8 *sprite = *(u8 **)(entity + 0x38);
    struct ActorChildState *state = (struct ActorChildState *)(parent + 4);
    u8 *dataTable = gGameStatus;
    struct ActorChildPart *child = allocEffectPart();
    u16 flag;
    u32 v;
    u32 *callbackSlot;
    u8 *ctrlBase;
    u8 b;

    state->part = child;
    if (child == NULL) {
        cleanupFailedEffectSpawn(entity);
        return;
    }
    state->handleA = 0;
    state->handleB = 0;
    state->handleC = 0;
    state->handleD = 0;

    child->variant = gMainWorkspace.parity & 1;
    state->part->kind = 2;
    state->part->layer = 8;
    state->part->gfxIndex = dataTable[0xC1 << 2];
    state->part->affine0 = 1;
    wide_1 = 1;
    state->part->affine1 = wide_1;
    state->part->affine2 = 0;
    state->part->affine3 = 0;
    state->part->affine4 = scalePercentSaturate16(*(u16 *)(dataTable + 0x2E2), 0x2D);
    state->part->frame = 5;
    state->part->animStep = 0x68;
    state->part->sprite = (u32)sprite;

    state->savedHandler = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)releaseActorEffectParts;
    {
        u32 xy = 0x200;
        *(u16 *)(sprite + 4) = xy;
        *(u16 *)(sprite + 6) = xy;
        *(u16 *)(sprite + 8) = 0;
    }
    *(u32 *)(sprite + 0x24) = 0x084EBCCC;

    startEffectTimer(parent + 0x20, 0, (void *)0x084EC160);
    stepDelayTimer(parent + 0x20, (s32)sprite);

    v = *(u16 *)(sprite + 2); do { flag = v & 0x10;
    do { if (flag != 0) {
        u32 v_a1;
        s32 wide_1_a1;
        v_a1 = 0xFFF00000;
        do { wide_1_a1 = *(u32 *)(entity + 0x7C); } while (0);
        *(u32 *)((u8 *)state + 0) = wide_1_a1 + v_a1;
    } else {
        u32 v_a2;
        s32 wide_1_a2;
        v_a2 = 0x100000;
        do { wide_1_a2 = *(u32 *)(entity + 0x7C); } while (0);
        *(u32 *)((u8 *)state + 0) = wide_1_a2 + v_a2;
    } } while (0);

    *(u32 *)((u8 *)state + 4) = *(u32 *)(entity + 0x8C);

    flag = *(u16 *)(sprite + 2) & 0x10;
    v = 0xA0000;
    if (flag != 0) {
        v = 0xFFF60000;
    } } while (0);
    *(u32 *)((u8 *)state + 8) = v;
    *(u32 *)((u8 *)state + 0x10) = 0x20;

    *((u8 *)((s16)*(s16 *)(entity + 0x22) * 2 + (u32)entity) + 0x19) = 0;
    callbackSlot = (u32 *)0x08671BB0;
    ctrlBase = entity + 0x18;
    invokeScriptStep(ctrlBase, entity + 0x22, *callbackSlot);
    {
        u8 *desc = (u8 *)((s16)*(s16 *)(entity + 0x22) * 2 + (u32)entity);
        *(u8 *)(desc + 0x19) = (u8)(*(u8 *)(desc + 0x19) + 1);
    }
    {
        u8 *p = ctrlBase + (s16)*(s16 *)(entity + 0x22) * 2;
        _call_via_r1(entity, *(u32 *)((u32)(*p) * 4 + *(u32 *)(entity + 0x14)));
    }
}
