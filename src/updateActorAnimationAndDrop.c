extern u32 gScriptCallbackTable[];

void setAnimationFrame(s32, void *, u16, u8);
void stepAnimationTrack(s32, void *);
void advanceMotion(void *, s32);
void invokeScriptStep(void *, void *, s32);

/* Advances the entity's animation and physics; when the animation ends it sets
 * the work object's resource bytes, launches the object downward with a new
 * animation frame and runs the next script step. */
/**
 * Advances the entity's animation and physics; when the animation ends it sets the work object's
 * resource bytes, launches the object downward with a new animation frame and runs the next script
 * step.
 */
void updateActorAnimationAndDrop(u8 *actor) {
    u8 *self = actor;
    s32 animHandle = *(s32 *)(self + 0x38);
    u8 *state = *(u8 **)(self + 0x3C);
    u8 *animTrack = state + 0x34;
    s32 zero;

    stepAnimationTrack(animHandle, animTrack);
    advanceMotion(state, 0);

    if (*animTrack & 2) {
        u8 *resource;
        resource = *(u8 **)(state + 0x28);
        zero = 0;
        resource[2] = 8;
        resource = *(u8 **)(state + 0x28);
        resource[3] = 1;
        *(s32 *)(state + 0x10) = zero;
        *(s32 *)(state + 0x14) = 0x2800;
        setAnimationFrame(animHandle, animTrack, 0x0F, 1);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zero;
        {
            u32 *callbackTable = gScriptCallbackTable;
            invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
        }
    }
}
