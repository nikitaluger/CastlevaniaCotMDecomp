extern void setSpriteFacingToTarget(void *, s32);
extern void forceAnimationFrame(void *, void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void playSound(u16);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable[];

/* Entity update: refresh the sprite's visibility flag, then when this
 * entity's sequence timer reaches 0x1E start an animation, clear an effect
 * field, play a sound, reset the timer and install the next callback. */
void updateActorSequenceTimer(void *entity) {
    u8 *self = (u8 *)entity;
    void *sprite = *(void **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *animation = work + 0x34;
    u8 *effectSlots = work + 0x48;
    setSpriteFacingToTarget(sprite, *(s32 *)(work + 8));
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x1E) {
        forceAnimationFrame(sprite, animation, 9, 0);
        setEffectBehavior(*(s32 *)(effectSlots + 8), 0);
        playSound(0x163);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *callbackTable = (s32 *)gScriptCallbackTable;
            invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
        }
    }
}
