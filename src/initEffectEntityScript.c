extern void playSound(s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void _call_via_r1(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern s16 gEffectAnimIndices_080CF47C[];

/**
 * Initializes an effect entity script: plays sound 0x80, selects and applies an
 * animation from the effect index table, resets the script command byte, invokes
 * the script setup step, then dispatches the entity's initial callback.
 */
void initEffectEntityScript(void *self) {
    void *handle;
    u8 *state;
    u8 *anim;
    u8 *state48;
    u8 *frameEntry;
    s32 animIndex;
    s32 *cbTable;

    handle = *(void **)(self + 0x38);
    state = *(u8 **)(self + 0x3C);
    anim = state + 0x34;
    state48 = state + 0x48;
    playSound(0x80);
    animIndex = gEffectAnimIndices_080CF47C[*(u8 *)(self + 0x4C)];
    setAnimationFrame(handle, anim, animIndex, 0);
    {
        u16 val = *(u16 *)((u8 *)handle + 0x28);
        u16 zero = 0;
        *(u16 *)(state48 + 0x02) = val;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
    }
    cbTable = (s32 *)0x08671BB0;
    frameEntry = self + 0x18;
    invokeScriptStep(frameEntry, self + 0x22, *cbTable);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    frameEntry = frameEntry + *(s16 *)(self + 0x22) * 2;
    _call_via_r1(self, *(void **)((u32)*frameEntry * 4 + *(u32 *)(self + 0x14)));
}
