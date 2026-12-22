extern void startEffectTimer(s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern s32 gScriptCallbackTable[];

/* Spawns this effect entity: points its sprite at the animation data, installs
 * the spawn script with a zeroed initial position, then advances the step byte
 * and dispatches the first state callback. */
/**
 * Spawns an effect entity: points its sprite at the animation data, installs the spawn script with a
 * zeroed initial position, then advances the step byte and dispatches the first state callback.
 */
void startEffectEntity(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *work = *(u8 **)(self + 0x6C);
    u8 *workMid = work + 4;
    *(s32 *)(*(u8 **)(self + 0x38) + 0x24) = 0x0850D3F8;
    startEffectTimer((s32)(work + 0x20), 0, (s32)0x0850D630);
    *(s32 *)(work + 4) = 0;
    *(s32 *)(workMid + 4) = 0;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    {
        s32 *handlerTable = gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *handlerTable);
    }
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    {
        u8 *stepPtr = self + 0x18;
        s16 stepIndex = *(s16 *)(self + 0x22);
        stepPtr += stepIndex * 2;
        sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + *stepPtr * 4));
    }
}
