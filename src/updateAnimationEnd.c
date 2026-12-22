void stepAnimationTrack(s32, void *);
void setAnimationFrame(s32, void *, s32, s32);
void invokeScriptStep(void *, void *, s32);

/* Animation-end update: clears the work's auxiliary state bytes, steps the
 * animation, and when that animation reports completion (bit 1) switches to
 * animation 4, marks the state finished and advances the entity's script. */
/**
 * Animation-end update: clears the work state's auxiliary bytes, steps the animation track, and when
 * the animation reports completion (bit 1) it switches to animation 4, marks the state finished and
 * advances the actor's script.
 */
void updateAnimationEnd(void *actor) {
    void *sprite = *(void **)((u8 *)actor + 0x38);
    u8 *workState = *(u8 **)((u8 *)actor + 0x3C);
    u8 *animState = workState + 0x34;
    u8 *auxState = *(u8 **)(workState + 0x28);
    s32 zero;
    zero = 0;
    *(auxState + 2) = zero;
    *(u8 *)(*(u32 *)(workState + 0x28) + 3) = zero;
    stepAnimationTrack((s32)sprite, animState);
    if (2 & *animState) {
        void **scriptCallbacks;
        setAnimationFrame((s32)sprite, animState, 4, 0);
        *(u8 *)(*(u32 *)(workState + 0x28) + 2) = 8;
        *(u8 *)(*(u32 *)(workState + 0x28) + 3) = 1;
        ((u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2))[0x19] = zero;
        scriptCallbacks = (void **)0x08671BB0;
        invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, (s32)*scriptCallbacks);
    }
}
