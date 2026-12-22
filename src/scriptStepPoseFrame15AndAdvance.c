extern void forceAnimationFrame(void *, void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void sub_08005E80(s32);
extern void invokeScriptStep(void *, void *, void *);
extern void sub_080C31E0(void *, void *);
extern void *gScriptCallbackTable;

/* AI script step: pose the sprite at frame 0xF, clear a part field and several work
 * flags, play cue 0x165, then advance the script and dispatch the next state callback. */
/**
 * Script step: pose the actor sprite at frame 15, reset effect/state flags, play sound 0x165, then
 * advance and dispatch the next script command.
 */
void scriptStepPoseFrame15AndAdvance(void *entity)
{
    u8 *self;
    void *sprite;
    u8 *work;
    u8 *animDesc;
    u8 *effectState;
    u8 *scriptPtr;
    s32 zero;
    void **scriptCallbacks;

    self = (u8 *)entity;
    sprite = *(void **)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    animDesc = work + 0x34;
    effectState = work + 0x48;

    forceAnimationFrame(sprite, animDesc, 0xF, 0);
    setEffectBehavior(*(s32 *)(effectState + 8), 0);

    zero = 0;
    *(u8 *)(effectState + 0x1F) = 1;
    *(u8 *)(work + 0x69) = (u8)zero;
    *(u8 *)(work + 0x6A) = (u8)zero;
    *(u8 *)(self + 0x4C) = (u8)zero;

    sub_08005E80(0x165);

    *(s8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = (s8)zero;
    scriptCallbacks = &gScriptCallbackTable;
    scriptPtr = self + 0x18;
    invokeScriptStep(scriptPtr, self + 0x22, *scriptCallbacks);

    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    scriptPtr = scriptPtr + *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(void **)(*(u32 *)(self + 0x14) + (*scriptPtr * 4)));
}
