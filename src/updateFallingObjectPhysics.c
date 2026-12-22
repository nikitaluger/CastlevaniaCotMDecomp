extern void initProjectilePositionFromParams(void *, void *, void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Falling-object update: apply gravity to the target's y velocity during its
 * first 16 frames; on frame 30 mark the object and its linked effect as landed,
 * give it its horizontal run speed, clear the part's frame counter and advance
 * the animation step; then run the shared motion/render update. */
/**
 * Falling-object update: applies gravity to the target's Y velocity during the first 16 frames; on
 * frame 30 marks the object and its linked effect as landed, gives it horizontal run speed, clears the
 * part's frame counter and advances the animation step; then runs the shared motion/render update.
 */
void updateFallingObjectPhysics(void *arg0)
{
    void *sprite;
    void *target;
    u8 *motionState;
    s16 partIndex;
    s32 partByteOffset;
    u8 *partBase;

    sprite = *(void **)((u8 *)arg0 + 0x38);
    target = *(void **)((u8 *)arg0 + 0x3C);
    motionState = (u8 *)target + 0x48;

    partIndex = *(s16 *)((u8 *)arg0 + 0x22);
    partByteOffset = partIndex * 2;
    partBase = (u8 *)partByteOffset + (s32)(u8 *)arg0;
    if (partBase[0x19] <= 0x0F) {
        *(u32 *)(motionState + 0x0C) += *(u32 *)(motionState + 0x18);
    }

    partIndex = *(s16 *)((u8 *)arg0 + 0x22);
    partByteOffset = partIndex * 2;
    partBase = (u8 *)partByteOffset + (s32)(u8 *)arg0;
    if (partBase[0x19] == 0x1E) {
        u8 *landedFlag;
        s32 noFrame;

        landedFlag = (u8 *)arg0 + 0x8C;
        noFrame = 0;
        *landedFlag = 1;
        *(u8 *)(*(u8 **)((u8 *)arg0 + 0x30) + 0x8C) = 1;
        *(u32 *)(motionState + 0x10) = 0x60000;

        partIndex = *(s16 *)((u8 *)arg0 + 0x22);
        partByteOffset = partIndex * 2;
        partBase = (u8 *)partByteOffset + (s32)(u8 *)arg0;
        partBase[0x19] = (u8)noFrame;

        {
            void **callbackTablePtr = &gScriptCallbackTable;
            void *state = (u8 *)arg0 + 0x18;
            void *index = (u8 *)arg0 + 0x22;
            invokeScriptStep(state, index, *callbackTablePtr);
        }
    }

    initProjectilePositionFromParams(arg0, sprite, target, motionState);
}
