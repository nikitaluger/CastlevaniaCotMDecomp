extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_08047164(void *, void *, void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern s16 D_080CF864[][1]; /* per-variant animation ids */

/* Timed spawner update: marks its auxiliary state active, and after 20 frames
 * plays the animation selected by the object's variant byte, emits the related
 * children, clears the frame counter and advances the script. */
/**
 * Timed spawner update: marks its auxiliary state active, and after 20 frames plays the animation
 * selected by the object's variant byte, emits the related children, clears the frame counter and
 * advances the script.
 */
void updateSpawnerTimer(void *arg0) {
    u8 *self = (u8 *)arg0;
    void *viewState;
    u8 *workState;
    u8 *animState;
    u8 *auxState;
    s32 *scriptHandlers;

    viewState = *(void **)(self + 0x38);
    workState = *(u8 **)(self + 0x3C);
    animState = workState + 0x34;
    auxState = workState + 0x48;
    *(u8 *)(*(u32 *)(auxState + 4) + 1) = 1;
    if (*((u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self) + 0x19) == 0x14) {
        setAnimationFrame(viewState, animState, D_080CF864[*(u8 *)(self + 0x4C)][0], 0);
        sub_08047164(arg0, workState, auxState, viewState);
        *((u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self) + 0x19) = 0;
        scriptHandlers = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptHandlers);
    }
}
