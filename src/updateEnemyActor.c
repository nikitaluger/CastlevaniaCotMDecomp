extern void advanceAnimTrack(void *, void *);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Enemy actor step: apply the current animation frame to the sprite, set a
 * behavior byte from an animation-indexed table, and on the animation's end
 * flag switch to frame 0xF, clear the script byte and dispatch the handler. */
/**
 * Per-frame enemy actor update: applies the current animation frame to the sprite, sets the effect
 * behavior from an animation-indexed table, and when the animation ends switches to frame 0xF, clears
 * the script byte and dispatches the script handler.
 */
void updateEnemyActor(void *actor)
{
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *anim = work + 0x34;
    u8 *state = work + 0x48;
    s32 animTable;
    s32 frameIndex;
    s32 frameTable;
    s16 animIndex;
    u16 behavior;
    u16 *frameEntry;

    advanceAnimTrack(sprite, anim);
    animTable = *(s32 *)(anim + 0x08);
    animIndex = *(s16 *)(anim + 0x0E);
    frameIndex = (s32)animIndex + (s32)*(u8 *)(anim + 0x01);
    frameTable = *(s32 *)animTable;
    frameEntry = (u16 *)(frameIndex * 4 + frameTable - 4);
    behavior = frameEntry[1];
    if (behavior == 0x54) {
        setEffectBehavior(*(s32 *)(state + 0x08), 3);
    } else if (behavior == 0x4B) {
        setEffectBehavior(*(s32 *)(state + 0x08), 2);
    } else {
        setEffectBehavior(*(s32 *)(state + 0x08), 0);
    }
    if ((*(u8 *)anim & 2) != 0) {
        setObjectAnimation(sprite, anim, 0xF, 0);
        setEffectBehavior(*(s32 *)(state + 0x08), 0);
        animIndex = *(s16 *)(self + 0x22);
        self[animIndex * 2 + 0x19] = 0;
        {
            void **handlerTable = &gScriptCallbackTable;
            invokeScriptStep(self + 0x18, self + 0x22, *handlerTable);
        }
    }
}
