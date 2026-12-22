/* Main object driving this effect spawn. */
struct MainObj {
    u8 _00[0x14];
    u32 scriptTable;    /* 0x14 */
    u8 _18[0x0A];
    s16 index;          /* 0x22 */
    u32 updateCb;       /* 0x24 */
    u8 _28[0x10];
    u32 target;         /* 0x38 */
    u8 _3C[0x30];
    u32 state;          /* 0x6C */
    u8 _70[0x0C];
    u32 kindA;          /* 0x7C */
    u8 _80[0x0C];
    u32 kindB;          /* 0x8C */
};

/* Graphics/animation descriptor allocated by allocEffectPart. */
struct GfxDesc {
    u8 _00;
    u8 type;            /* 0x01 */
    u8 layer;           /* 0x02 */
    u8 priority;        /* 0x03 */
    u16 gfxIndex;       /* 0x04 */
    u16 anim0, anim1, anim2, anim3, anim4; /* 0x06..0x0E */
    u32 object;         /* 0x10 */
    u8 _14[0x02];
    u16 flag;           /* 0x16 */
    u16 id;             /* 0x18 */
};

/* Mutable state of the spawned effect (stateHeader+4). */
struct EffectState {
    u8 _00[0x04];
    u32 kindB;          /* 0x04 */
    u32 f08;            /* 0x08 */
    u32 flags;          /* 0x0C */
    u8 _10[0x08];
    u32 updateCb;       /* 0x18 */
    u8 _1C[0x10];
    struct GfxDesc *gfx; /* 0x2C */
    u32 counter0;       /* 0x30 */
    u32 counter1;       /* 0x34 */
    u32 counter2;       /* 0x38 */
    u32 counter3;       /* 0x3C */
    u8 _40[0x08];
    u32 f48;            /* 0x48 */
};

/* Header of the spawned effect, referenced by the main object at +0x6C. */
struct EffectHeader {
    u8 _00[0x04];
    u32 kindA;          /* 0x04 */
    u8 _08[0x18];
    u32 f20;            /* 0x20 */
};

/* Object referenced by the main object at +0x38. */
struct Target {
    u8 _00[0x04];
    u16 scaleX;         /* 0x04 */
    u16 scaleY;         /* 0x06 */
    u16 rotation;       /* 0x08 */
    u8 _0A[0x1A];
    u32 scriptAddr;     /* 0x24 */
};

extern u8 gGameStatus[];
extern struct { u8 _0[0x1510]; u8 f1510; } gMainWorkspace;

void startEffectTimer(u32, u32, u32);
void *allocEffectPart(void);
void cleanupFailedEffectSpawn(void *);
u16 scalePercentSaturate16(u16, u32);
void _call_via_r1(u32, u32);
void invokeScriptStep(u32, u32, u32);
extern void releaseActorEffectParts(void);

/* Spawn an effect from a main object's script: allocate its graphics descriptor,
   initialise the effect state and target, build its script and dispatch the
   current step through the timer callback table. */
void spawnMainObjectEffect(struct MainObj *obj) {
    struct EffectHeader *stateHeader = (struct EffectHeader *)obj->state;
    struct EffectState *state = (struct EffectState *)((u8 *)stateHeader + 4);
    struct Target *target = (struct Target *)obj->target;
    struct GfxDesc *gfx;
    u32 zero;
    u8 *data = gGameStatus;
    u8 *scriptPtr;
    u32 *cmdTable;

    gfx = (struct GfxDesc *)allocEffectPart();
    state->gfx = gfx;
    if (gfx == 0) {
        cleanupFailedEffectSpawn(obj);
        return;
    }
    zero = 0;
    state->counter0 = zero;
    state->counter1 = zero;
    state->counter2 = zero;
    state->counter3 = zero;
    gfx->type = 1 & gMainWorkspace.f1510;
    state->gfx->layer = 2;
    state->gfx->priority = 8;
    state->gfx->gfxIndex = *(u8 *)(data + (0xC1 << 2));
    state->gfx->anim0 = 3;
    state->gfx->anim1 = 3;
    state->gfx->anim2 = zero;
    state->gfx->anim3 = zero;
    state->gfx->anim4 = scalePercentSaturate16(*(u16 *)(data + 0x2E2), 0x32);
    state->gfx->flag = 5;
    state->gfx->id = MAIN_OBJ_EFFECT_GFX_ID;
    state->gfx->object = (u32)target;
    state->updateCb = obj->updateCb;
    obj->updateCb = (u32)&releaseActorEffectParts;
    target->scaleX = 0x100;
    target->scaleY = 0x100;
    target->rotation = zero;
    target->scriptAddr = MAIN_OBJ_EFFECT_SCRIPT_TABLE;
    startEffectTimer((u32)((u8 *)stateHeader + 0x20), 0, MAIN_OBJ_EFFECT_TIMER_DATA);
    stateHeader->kindA = obj->kindA;
    state->kindB = obj->kindB;
    state->f08 = zero;
    state->flags = 0x4000;
    state->f48 = 0x30;
    *(u8 *)((u8 *)obj + (s16)obj->index * 2 + 0x19) = zero;
    cmdTable = (u32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
    scriptPtr = (u8 *)obj + 0x18;
    invokeScriptStep((u32)scriptPtr, (u32)((u8 *)obj + 0x22), *cmdTable);
    {
        u8 *bytePtr = (u8 *)((s16)obj->index * 2 + (u32)obj) + 0x19;
        *bytePtr = *bytePtr + 1;
    }
    scriptPtr += (s16)obj->index * 2;
    _call_via_r1((u32)obj, *(u32 *)((u32)obj->scriptTable + *(u8 *)scriptPtr * 4));
}
