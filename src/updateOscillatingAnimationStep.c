extern s32 setAnimationFrame(void *, void *, s16, s32);
extern s32 invokeScriptStep(void *, void *, u32);

extern s16 gOscillatingAnimFrameIds[];

/* Cycles the actor's animation frame counter up or down according to its
 * direction flag; at either end of the cycle, clears the action byte and
 * advances the script. */
/**
 * Ticks an oscillating sprite animation forward or backward based on direction, then advances the
 * script when the frame counter reaches either end.
 */
void updateOscillatingAnimationStep(void *entity) {
    void *sprite;
    u8 *animator;
    u8 *frameCounterPtr;
    u32 *stepCallbacks;
    s32 direction;
    u32 frame;
    sprite = *(void **)((u8 *)entity + 0x38);
    animator = (u8 *)(*(void **)((u8 *)entity + 0x3C)) + 0x34;
    if (!(*(u8 *)((u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity) + 0x19) & 7)) {
        direction = *(s16 *)((u8 *)entity + 0x84);
        if (direction < 0) {
            frameCounterPtr = (u8 *)entity + 0x8C;
            frame = *frameCounterPtr + 1;
        } else {
            frameCounterPtr = (u8 *)entity + 0x8C;
            frame = *frameCounterPtr - 1;
        }
        *frameCounterPtr = frame;
        setAnimationFrame(sprite, animator, gOscillatingAnimFrameIds[*(u8 *)((u8 *)entity + 0x8C)], 0);
    }
    frame = *(u8 *)((u8 *)entity + 0x8C);
    if (frame == 0 || frame == 4) {
        *(u8 *)((u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity) + 0x19) = 0;
        stepCallbacks = (u32 *)0x08671BB0;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *stepCallbacks);
    }
}
