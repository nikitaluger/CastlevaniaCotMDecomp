extern void *spawnBudgetedEffect(u32, s32);
extern s32 getSpriteFacingSign(void *);
extern void invokeScriptStep(void *, void *, s32);
extern u8 gMainWorkspace[];

/* Spawns a facing-aware budgeted effect for the actor, adjusts its offsets from actor state, sets effect kind, resets the timer, then runs the timer callback. */
void spawnFacingBudgetedActorFlagEffect(void *actor) {
    u32 effectKindOffset;
    u8 *spriteObj;
    u8 *refObj;
    u8 *actorState;
    u8 *timerField;
    void *effect;
    s32 isNeg;
    s32 fixedCoord;
    u16 effectKindVal;
    s32 *timerCallback;

    effectKindOffset = POSE_WORKSPACE_KIND;
    spriteObj = *(u8 **)((u8 *)actor + 0x38);
    refObj = *(u8 **)((u8 *)actor + 0xAC);
    actorState = *(u8 **)((u8 *)actor + 0x3C);
    timerField = actorState + 0x48;
    effect = spawnBudgetedEffect(*(u32 *)((u8 *)gMainWorkspace + effectKindOffset), 0xDD);
    if (effect != NULL) {
        if (getSpriteFacingSign(spriteObj) > 0) {
            fixedCoord = *(s32 *)(actorState + 8);
            isNeg = fixedCoord < 0;
            if (isNeg) fixedCoord += 0xFFFF;
            { u16 val = (fixedCoord >> 16) + 8; *(u16 *)((u8 *)effect + 0x4C) = val; }
            *(u16 *)((u8 *)effect + 0x5C) = 1;
        } else {
            fixedCoord = *(s32 *)(actorState + 8);
            isNeg = fixedCoord < 0;
            if (isNeg) fixedCoord += 0xFFFF;
            { u16 val = (fixedCoord >> 16) - 8; u16 *p = (u16 *)((u8 *)effect + 0x4C); u16 z = 0; *p = val; *(u16 *)((u8 *)effect + 0x5C) = z; }
        }
        if (2 & *(u16 *)(*(u32 *)(refObj + 4) + 6)) {
            fixedCoord = *(s32 *)(actorState + 0xC);
            isNeg = fixedCoord < 0;
            if (isNeg) fixedCoord += 0xFFFF;
            { u16 val = (fixedCoord >> 16) + 3; *(u16 *)((u8 *)effect + 0x54) = val; }
        } else {
            fixedCoord = *(s32 *)(actorState + 0xC);
            isNeg = fixedCoord < 0;
            if (isNeg) fixedCoord += 0xFFFF;
            { u16 val = (fixedCoord >> 16) - 3; *(u16 *)((u8 *)effect + 0x54) = val; }
        }
        effectKindVal = *(u16 *)(actorState + 0x1C);
        *(u16 *)((u8 *)effect + 0x64) = effectKindVal;
    }
    { s32 zero = 0; *(u16 *)(timerField + 4) = 0x28; ((u8 *)actor)[(*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19] = (u8)zero; }
    timerCallback = (s32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
    invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *timerCallback);
}
