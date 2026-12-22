extern void setAnimationFrame(void *, void *, s32, s32);
extern void sub_080C31E8(void *, void *, s32, void *);
extern s32 signedRemainder(s32, s32);

struct PhaseWork { u8 _0[8]; s32 x; s32 y; };
struct PhaseActor {
    u8 _0[0x22];
    s16 stepIndex;
    u8 _24[0x14];
    void *sprite;
    struct PhaseWork *work;
};
struct PhaseStep { u8 _0[0x18]; u8 command; u8 flag; };
struct PhaseClock { u8 _0[0x189C]; u32 phaseCounter; };
extern struct PhaseClock gMainWorkspace;
extern void *gScriptStepCallbacks;

/**
 * Point this actor's animation at frame 0 and, when its position-derived phase
 * (x + 3*y, in whole pixels, modulo 330) equals the global phase counter modulo
 * 330, clear the current step flag and dispatch script callback 1.
 */
void updateActorPhaseAndScript(struct PhaseActor *actor) {
    struct PhaseWork *work;
    void *sprite;
    s32 xPhase, yPhase, phase, phaseMod;

    sprite = actor->sprite;
    work = actor->work;
    setAnimationFrame(sprite, (u8 *)work + 0x34, 0, 0);
    xPhase = work->x / 0x10000;
    yPhase = (work->y * 3) / 0x10000;
    phase = xPhase + yPhase;
    phaseMod = signedRemainder(phase, 0x14A);
    if (signedRemainder(gMainWorkspace.phaseCounter, 0x14A) == phaseMod) {
        ((struct PhaseStep *)((u8 *)actor + actor->stepIndex * 2))->flag = 0;
        {
            void **fn = &gScriptStepCallbacks;
            sub_080C31E8((u8 *)actor + 0x18, (u8 *)actor + 0x22, 1, *fn);
        }
    }
}
