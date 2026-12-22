void stepAnimationTrack(void *, void *);
void setAnimationFrameAndRecord(void *, void *, void *, u16);
void _call_via_r3(void *, void *, s32, s32);
extern u16 gVariantAnimFrameTable[];
extern s32 gScriptStepCallbacks;

/* Updates the entity's animation; when the animation ends it plays the part's
 * animation for the entity's variant, raises the work object by one unit,
 * clears the step byte and restarts the script step with argument 1. */
void updateActorAnimationAndLift(void *arg0)
{
    u8 *self = arg0;
    void *animHandle;
    u8 *state;
    u8 *animTrack;
    u8 *part;

    animHandle = *(void **)(self + 0x38);
    state = *(u8 **)(self + 0x3C);
    animTrack = state + 0x34;
    part = state + 0x48;
    stepAnimationTrack(animHandle, animTrack);
    if (*animTrack & 2) {
        u16 frame;
        frame = gVariantAnimFrameTable[*(u8 *)(self + 0x4C)];
        setAnimationFrameAndRecord(animHandle, animTrack, part, frame);
        *(s32 *)(state + 0x0C) += 0x10000;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *callbackTable = &gScriptStepCallbacks;
            _call_via_r3(self + 0x18, self + 0x22, 1, *callbackTable);
        }
    }
}
