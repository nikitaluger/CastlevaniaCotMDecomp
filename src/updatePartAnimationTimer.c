extern u32 gPoseScriptCallbacks[];

void stepAnimationTimer(s32, s32, void *, s32, s32);
void invokeScriptStep(void *, void *, s32);

/* Ticks the object part's frame animation; when its countdown reaches zero it
 * clears a flag on each linked object and runs the next script step, then
 * advances the part's frames (0x0C frames of 8 ticks). */
/**
 * Ticks the object part's frame animation; when its countdown reaches zero it clears a flag on each
 * linked object and runs the next script step, then advances the part's frames (12 frames of 8 ticks).
 */
void updatePartAnimationTimer(u8 *actor) {
    u32 *animHandle;
    u8 *state;
    u8 *animTrack;
    u8 *part;
    s32 frameCountdown;
    u8 *stepBase;
    u8 *stepIndexPtr;
    u32 *callbackTable;
    u8 *node;

    animHandle = *(u32 **)(actor + 0x38);
    state = *(u8 **)(actor + 0x3C);
    animTrack = state + 0x34;
    part = state + 0x48;
    frameCountdown = *(s32 *)(part + 0xC) - 1;
    *(s32 *)(part + 0xC) = frameCountdown;
    if (frameCountdown == 0) {
        node = *(u8 **)(actor + 0x30);
        callbackTable = gPoseScriptCallbacks;
        stepBase = actor + 0x18;
        stepIndexPtr = actor + 0x22;
        if (node != NULL) {
            do {
                *(u8 *)(node + 0x6C) = 0;
                node = *(u8 **)(node + 0x2C);
            } while (node != NULL);
        }
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        invokeScriptStep(stepBase, stepIndexPtr, *callbackTable);
    }
    stepAnimationTimer((s32)animHandle, (s32)animTrack, part, 0x0C, 8);
}
