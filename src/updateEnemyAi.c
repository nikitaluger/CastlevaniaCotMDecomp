struct Enemy {
    u8 _0[0x18]; u8 f18; u8 _19[9]; s16 f22; u8 _24[0x14];
    u32 f38; u8 _3C[0x30]; u32 f6C;
};
struct EnemyState { u8 _0[0xD0]; u16 fD0; u16 fD2; };
struct AiWork { u8 _0[8]; u32 f08; u32 f0C; u8 _10[0x1A]; u16 f2A; u16 f2C; u8 _2E[0x12]; u32 f40; u8 _44[0x80]; u32 fC4; };
extern s32 syncViewPosition(void *, void *);
extern void resetActionResultState(void *, void *, void *, void *);
extern void sub_0806AB04(void *, void *, void *, void *);
extern void sub_0806A7AC(void *, void *, s32);
extern void sub_0806A884(void *, void *);
extern void loadActorDefinition(void *, s32);
extern void startEffectTimer(void *, s32, void *);
extern u16 sub_0806BCD8(void *, void *, void *, void *);
extern void sub_0806C6B0(void *, void *, void *, void *);
extern void stepDelayTimer(void *, void *);
extern void sub_080C31E8(void *, void *, s32, void *);
extern void startScriptStep(void *, void *, s32);
extern void *gScriptCmdCallbackTable;
extern void *gScriptStepCallbacks;
extern void *gMenuScriptCallback;

/*
 * Per-frame AI update for an enemy: run the shared camera/AI-work setup, apply
 * the movement step, tick the script timer and dispatch script commands for the
 * current state (with special moves for enemy type 0x14).
 */
void updateEnemyAi(struct Enemy *enemy) {
    struct EnemyState *state; struct AiWork *work; struct AiWork *workEnd; s32 sprite; s32 status; u8 *timer; s32 *scriptTable;
    state = (struct EnemyState *)enemy->f6C;
    workEnd = (struct AiWork *)((u8 *)state + 4);
    sprite = enemy->f38;
    work = workEnd;
    status = syncViewPosition(work, work);
    if (status != 0) return;
    resetActionResultState(enemy, (void *)sprite, work, work);
    if (work->f2A > 1) state->fD0 |= 2;
    sub_0806AB04(enemy, (void *)sprite, work, work);
    if (work->f40 == 0) {
        sub_0806A7AC((void *)sprite, work, 0x10);
        *(u8 *)((u32)enemy->f22 * 2 + (u32)enemy + 0x17) = status;
        { void **script = &gMenuScriptCallback; sub_080C31E8((u8 *)enemy + 0x18, (u8 *)enemy + 0x22, 3, *script); }
    }
    sub_0806A884((void *)sprite, work);
    timer = (u8 *)state + 0x2C;
    stepDelayTimer(timer, (void *)sprite);
    if (enemy->f18 == 0x14) {
        switch (work->f2C) {
        case 3:
            loadActorDefinition(work, 0x87);
            if (state->fD2 & 0x200) {
                loadActorDefinition(work, 0x1D);
                startEffectTimer(timer, 0, (void *)0x0846B23C);
                work->f08 = (u32)status;
                work->f0C = (u32)status;
                *(u8 *)((u32)enemy->f22 * 2 + (u32)enemy + 0x19) = status;
                { void **script = &gScriptStepCallbacks; sub_080C31E8((u8 *)enemy + 0x18, (u8 *)enemy + 0x22, 3, *script); }
            }
            break;
        case 4:
            loadActorDefinition(work, 0x88);
            *(u8 *)((u32)enemy->f22 * 2 + (u32)enemy + 0x19) = status;
            scriptTable = (s32 *)0x08671BB0;
            startScriptStep((u8 *)enemy + 0x18, (u8 *)enemy + 0x22, *scriptTable);
            break;
        }
    }
    workEnd->fC4 = sub_0806BCD8(enemy, (void *)sprite, workEnd, work);
    if (workEnd->fC4 != 0) {
        stepDelayTimer((u8 *)workEnd + 0x28, (void *)sprite);
        *(u8 *)((u32)enemy->f22 * 2 + (u32)enemy + 0x17) = 0;
        { void **script = &gMenuScriptCallback; sub_080C31E8((u8 *)enemy + 0x18, (u8 *)enemy + 0x22, workEnd->fC4, *script); }
    }
    sub_0806C6B0(enemy, (void *)sprite, workEnd, work);
}
