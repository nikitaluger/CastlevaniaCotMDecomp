extern void startEffectTimer(s32, s32, s32);
extern void playSound(s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, s32);
extern s32 gScriptCallbackTable[];

/**
 * Spawn-time setup for a scripted effect entity: points the view at its
 * graphics table, initialises the hitbox/animation parameters and plays the
 * spawn sound, then runs the first animation command and dispatches the state
 * callback.
 */
void initEffectScriptSpawnVariantA7E8(void *entity) {
    u8 *self = (u8 *)entity;
    u8 *effect = *(u8 **)(self + 0x6C);
    u8 *effectState = effect + 4;
    *(s32 *)(*(u8 **)(self + 0x38) + 0x24) = 0x08507BA0;
    startEffectTimer((s32)(effect + 0x20), 0, (s32)0x08507E24);
    *(s32 *)(effect + 4) = 0x00A80000;
    *(s32 *)(effectState + 4) = 0x00680000;
    *(s32 *)(effectState + 8) = (s32)0xFFFE0000;
    *(s32 *)(effectState + 0x0C) = 0x0000A000;
    *(s32 *)(effectState + 0x10) = 0x34;
    playSound(0x19D);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    {
        s32 *cmdTable = gScriptCallbackTable;
        invokeScriptStep(self + 0x18, self + 0x22, *cmdTable);
    }
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    {
        u8 *scriptCursor = self + 0x18;
        s16 scriptIndex = *(s16 *)(self + 0x22);
        scriptCursor += scriptIndex * 2;
        sub_080C31E0(self, *(s32 *)(*(u32 *)(self + 0x14) + *scriptCursor * 4));
    }
}
