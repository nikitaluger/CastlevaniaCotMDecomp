extern void *spawnBudgetedEffect(u32, s32);
extern s32 getSpriteFacingSign(void *);
extern void invokeScriptStep(void *, void *, s32);
extern u8 gMainWorkspace[];

/* Spawns a budgeted effect offset in the actor's facing direction, copies the
 * actor's kind to it, then resets the script step timer and dispatches the
 * main-object timer callback. */
void spawnFacingBudgetedActorEffect(void *entity) {
    u32 kindOffset = POSE_WORKSPACE_KIND;
    u8 *sprite;
    u8 *posRef;
    u8 *actorState;
    u8 *stepBase;
    void *effect;
    s32 neg;
    s32 coord;
    u32 xVelocity;
    u16 unusedBits;
    u16 kind;
    s32 *callbackTable;

    sprite = *(u8 **)((u8 *)entity + 0x38);
    posRef = *(u8 **)((u8 *)entity + 0xAC);
    actorState = *(u8 **)((u8 *)entity + 0x3C);
    stepBase = actorState + 0x48;
    effect = spawnBudgetedEffect(*(u32 *)((u8 *)gMainWorkspace + kindOffset), 0xDC);
    if (effect != NULL) {
        if (getSpriteFacingSign(sprite) > 0) {
            coord = *(s32 *)(actorState + 8);
            neg = coord < 0;
            if (neg) coord += FIXED_TRUNC_BIAS;
            { u16 val = (coord >> 16) + 0x14; *(u16 *)((u8 *)effect + 0x4C) = val; }
            xVelocity = 0xE0 << 9;
        } else {
            coord = *(s32 *)(actorState + 8);
            neg = coord < 0;
            if (neg) coord += FIXED_TRUNC_BIAS;
            { u16 val = (coord >> 16) - 0x14; *(u16 *)((u8 *)effect + 0x4C) = val; }
            xVelocity = 0xFFFE4000;
        }
        *(u32 *)((u8 *)effect + 0x5C) = xVelocity;
        if (2 & *(u16 *)(*(u32 *)(posRef + 4) + 6)) {
            coord = *(s32 *)(actorState + 0xC);
            neg = coord < 0;
            if (neg) coord += FIXED_TRUNC_BIAS;
            { u16 val = (coord >> 16) + 0xC; *(u16 *)((u8 *)effect + 0x54) = val; }
        } else {
            coord = *(s32 *)(actorState + 0xC);
            neg = coord < 0;
            if (neg) coord += FIXED_TRUNC_BIAS;
            { u16 val = (coord >> 16) - 0xC; *(u16 *)((u8 *)effect + 0x54) = val; }
        }
        *(u32 *)((u8 *)effect + 0x6C) = 0;
        kind = *(u16 *)(actorState + 0x1C);
        *(u16 *)((u8 *)effect + 0x7C) = kind;
    }
    { s32 zero = 0; *(u16 *)(stepBase + 4) = 0x14; ((u8 *)entity)[(*(s16 *)((u8 *)entity + 0x22) * 2) + 0x19] = (u8)zero; }
    callbackTable = (s32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
    invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *callbackTable);
}
