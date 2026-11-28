extern s32 gScriptStepCallbacks;
extern s32 stepDelayTimer(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern void spawnActorStateEffect(void *, void *);
extern void sub_0806A884(void *, void *);
extern s32 syncViewPosition(void *, void *);
extern void resetActionResultState(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void sub_0806AB04(void *, void *, void *, void *);
extern s32 sub_0806BCD8(void *, void *, void *, void *);
extern void sub_080C31E8(void *, void *, s32, s32);

/* Per-frame actor AI step: syncs the view, resets result flags and runs the action setup, then dispatches script steps for an idle state, an expired no-direction timer and the computed follow-up code before the common update tail. */
void updateActorAiStep(u8 *actor) {
    u8 *work = *(u8 **)(actor + 0x6C);
    u8 *ai = work + 4;
    u8 *target = *(u8 **)(actor + 0x38);
    s32 check = syncViewPosition(ai, ai);
    u8 *timer;
    s32 nextStep;
    u16 nextStep16;
    if (check != 0) return;
    resetActionResultState(actor, target, ai, ai);
    sub_0806AB04(actor, target, ai, ai);
    if (*(u32 *)(ai + 0x40) == 0) {
        *(u32 *)(ai + 0x4C) = 1;
        { u8 *stateByte = (u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor);
          *(u8 *)(stateByte + 0x19) = (u8)check; }
        { s32 *cmdTable = &gScriptStepCallbacks;
          sub_080C31E8(actor + 0x18, actor + 0x22, 0x2C, *cmdTable); }
    }
    sub_0806A884(target, ai);
    timer = work + 0x2C;
    if (stepDelayTimer(timer, target) == 0) {
        startEffectTimer(timer, 0, (void *)ACTION_ALT_ANIM_NO_DIR);
        { u8 *stateByte = (u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor);
          *(u8 *)(stateByte + 0x19) = (u8)check; }
        { s32 *cmdTable = &gScriptStepCallbacks;
          sub_080C31E8(actor + 0x18, actor + 0x22, ACTION_ALT_STEP_NO_DIR, *cmdTable); }
    }
    spawnActorStateEffect(actor, ai);
    nextStep = sub_0806BCD8(actor, target, ai, ai);
    work += 0xC8;
    nextStep16 = (u16)nextStep;
    *(u32 *)work = nextStep16;
    if (nextStep16 != 0) {
        stepDelayTimer(timer, target);
        { u8 *stateByte = (u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor);
          *(u8 *)(stateByte + 0x19) = (u8)check; }
        { s32 *cmdTable = &gScriptStepCallbacks;
          sub_080C31E8(actor + 0x18, actor + 0x22, *(u32 *)work, *cmdTable); }
    }
    sub_0806C6B0(actor, target, ai, ai);
}
