extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *);
extern s16 scalePercentSaturate16(u16, s32);
extern void _call_via_r1(void *, s32);
extern void startScriptStep(void *, void *, s32);

struct GlobalState { u8 _0[0x1510]; u8 flags; };
extern struct GlobalState gMainWorkspace;
extern u8 gGameStatus[];
extern s32 gScriptCmdCallbackTable;

/* Render layer for the moving-attack effect: the first 0x14 bytes are the
 * shared sprite-layer layout, 0x16/0x18 are extra timers. */
struct AttackLayer {
    u8 mode;
    u8 active;
    u8 layer;
    u8 priority;
    u16 tileIndex;
    u16 affine0;
    u16 affine1;
    u16 affine2;
    u16 affine3;
    u16 palette;
    void *object;
    u8 _12[2];
    u16 timerA;
    u16 timerB;
};

/* Effect work block: +4 of the pointer held in the owner's +0x6C slot. */
struct AttackWork {
    u8 _0[4];
    void *f4;
    u8 _1[0x10 - 8];
    void *f10;
    u8 _2[0x18 - 0x14];
    void *f18;
    u8 _3[0x2C - 0x1C];
    struct AttackLayer *layer;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
};

/* Script owner driving the effect: +0x14 step-handler table, +0x22 step
 * index, +0x24 update callback, +0x38 main object, +0x6C work slot. */
struct ScriptOwner {
    u8 _0[0x14];
    void *handlerTable;
    u8 _1[0x22 - 0x18];
    s16 scriptIndex;
    void *updateCallback;
    u8 _2[0x38 - 0x28];
    void *linkedObj;
    u8 _3[0x6C - 0x3C];
    void *workSlot;
};

static inline u32 bitOne(u16 v)
{
    u32 m = 1;
    m &= v;
    return m;
}

/* Allocate and configure the moving attack's render layer from gGameStatus,
 * swap the owner's update callback to releaseActorEffectParts (thumb address),
 * then dispatch the next script step. */
void setupMovingAttackEffect(struct ScriptOwner *entity)
{
    struct AttackWork *work;
    void *linkedObj;
    u8 *globals;
    struct AttackLayer *layer;
    s32 zero;
    s32 zero2;

    work = (struct AttackWork *)((u8 *)entity->workSlot + 4);
    linkedObj = entity->linkedObj;
    globals = gGameStatus;
    layer = allocEffectPart();
    work->layer = layer;
    if (layer == 0) {
        cleanupFailedEffectSpawn(entity);
        return;
    }
    zero = 0;
    work->f30 = zero;
    work->f34 = zero;
    work->f38 = zero;
    work->f3C = zero;
    layer->active = (u8)bitOne(gMainWorkspace.flags);
    work->layer->layer = 2;
    work->layer->priority = 8;
    work->layer->tileIndex = globals[0x304];
    zero2 = 0;
    work->layer->affine0 = 0x20;
    work->layer->affine1 = 0x28;
    work->layer->affine2 = zero;
    work->layer->affine3 = zero;
    work->layer->palette = scalePercentSaturate16(*(u16 *)(globals + 0x2E2), 0x16);
    work->layer->timerA = 0x3C;
    work->layer->timerB = 0x7A;
    work->layer->object = linkedObj;
    work->f18 = entity->updateCallback;
    entity->updateCallback = (void *)0x0808449D;
    work->f10 = zero;
    *(u8 *)((u8 *)entity + entity->scriptIndex * 2 + 0x19) = zero2;
    {
        s32 *fn = &gScriptCmdCallbackTable;
        u8 *scriptPtr = (u8 *)entity + 0x18;
        startScriptStep(scriptPtr, &entity->scriptIndex, *fn);
        (*(u8 *)((u8 *)entity + entity->scriptIndex * 2 + 0x19))++;
        scriptPtr += entity->scriptIndex * 2;
        _call_via_r1(entity, *(s32 *)((u8 *)entity->handlerTable + *scriptPtr * 4));
    }
}
