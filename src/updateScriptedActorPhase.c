extern s32 stepDelayTimer(s32, s32);
extern s32 startEffectTimer(s32, s32, s32);
extern s32 sub_08005E80(s32);
extern s32 sub_0806D588(s32, s32);
extern s32 invokeScriptStep(void *, void *, s32);

/* Event phase counter in the large game state block. */
struct GameGlobals { u8 _0[0x1C]; u32 eventPhase; };
extern struct GameGlobals gMainWorkspace;

/* Scripted actor step: once the event phase is 1, spawn the effect described
 * by D_08502D90, move the phase to 0x10, stop sound 0x1BF, clear the script
 * step byte and advance, then keep the actor timer and sprite position up. */
/**
 * Per-actor update step for scripted events. Once the event phase is 1 it starts the effect described
 * by D_08502D90 on the work block's timer, advances the phase to 0x10, stops sound 0x1BF, clears the
 * current script step byte and invokes the script callback. It then ticks the actor's delay timer and
 * snaps the sprite to the work position.
 */
void updateScriptedActorPhase(void *arg0) {
    u8 *self = (u8 *)arg0;
    s32 workBlock;
    s32 sprite;
    s32 workPos;

    workBlock = *(s32 *)(self + 0x6C);
    workPos = workBlock + 4;
    sprite = *(s32 *)(self + 0x38);
    if (gMainWorkspace.eventPhase == 1) {
        startEffectTimer(workBlock + 0x20, 0, 0x08502D90);
        gMainWorkspace.eventPhase = 0x10;
        sub_08005E80(0x1BF);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *lit = (s32 *)0x08671BB0;
            invokeScriptStep(self + 0x18, self + 0x22, *lit);
        }
    }
    stepDelayTimer(workBlock + 0x20, sprite);
    sub_0806D588(sprite, workPos);
}
