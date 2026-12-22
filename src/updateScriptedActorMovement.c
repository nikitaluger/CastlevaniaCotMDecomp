extern void playSound(s32);
extern void setObjectAnimation(s32, void *, s32, s32);
extern void executeMoveCommand(void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
struct S_02025FF0_1754 { u8 _0[0x1754]; s32 v; };
extern struct S_02025FF0_1754 gMainWorkspace;

/**
 * Advances a scripted actor's movement each frame and, when its action flag is
 * set, clamps the global mode timer up to 0x11, plays the action sound, switches
 * to animation 15, clears the part's behavior, and dispatches the next script step.
 */
void updateScriptedActorMovement(void *arg0) {
    u8 *self = (u8 *)arg0;
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *actor = *(u8 **)(self + 0x3C);
    u8 *animState = actor + 0x34;
    u8 *parts = actor + 0x48;
    s32 *callbackTable;
    executeMoveCommand(actor, 0x2D82, 0);
    if (*(u16 *)(actor + 2) & 4) {
        if (gMainWorkspace.v <= 0x10) gMainWorkspace.v = 0x11;
        playSound(0x167);
        setObjectAnimation(sprite, animState, 0xF, 0);
        setEffectBehavior(*(s32 *)(parts + 8), 0);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
    }
}
