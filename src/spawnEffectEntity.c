extern void startEffectTimer(s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern s32 gScriptCallbackTable[];

/* Spawns this effect entity: points its sprite at the animation data, installs
 * the spawn script with the initial position (7.0, 8.0 in 16.16 fixed point),
 * then advances the step byte and dispatches the first state callback. */
/**
 * Spawns an effect entity: points its sprite at the animation data, installs the spawn script at the
 * initial position (7.0, 8.0 in 16.16 fixed point), then advances the step byte and dispatches the
 * first state callback.
 */
void spawnEffectEntity(void *entity) {
    u8 *entityBytes = (u8 *)entity;
    u8 *actorWork = *(u8 **)(entityBytes + 0x6C);
    u8 *motion = actorWork + 4;
    *(s32 *)(*(u8 **)(entityBytes + 0x38) + 0x24) = 0x084FEB68;
    startEffectTimer((s32)(actorWork + 0x20), 0, (s32)0x084FEBF0);
    *(s32 *)(actorWork + 4) = 0x00700000;
    *(s32 *)(motion + 4) = 0x00800000;
    *(u8 *)(entityBytes + *(s16 *)(entityBytes + 0x22) * 2 + 0x19) = 0;
    {
        s32 *scriptCallbacks = gScriptCallbackTable;
        invokeScriptStep(entityBytes + 0x18, entityBytes + 0x22, *scriptCallbacks);
    }
    *(u8 *)(entityBytes + *(s16 *)(entityBytes + 0x22) * 2 + 0x19) += 1;
    {
        u8 *stepEntry = entityBytes + 0x18;
        s16 stepIndex = *(s16 *)(entityBytes + 0x22);
        stepEntry += stepIndex * 2;
        sub_080C31E0(entityBytes, *(void **)(*(u32 *)(entityBytes + 0x14) + *stepEntry * 4));
    }
}
