extern void playSound(s32);
extern void setObjectAnimation(s32, void *, s32, s32);
extern void executeMoveCommand(void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, s32);
struct GameState {
    u8 _0[0x1754];
    s32 v; /* 0x1754: global timer kept at a minimum of 0x11 (17 frames) */
};
extern struct GameState gMainWorkspace;

/* When an actor's action flag is set, advances its movement command, keeps the
 * global action timer at its minimum of 0x11, plays sound cue 0x167, starts
 * animation 0xF on its sprite, clears the selected part field, and advances
 * the script step with the first main-object timer callback. */
void updateActorActionStep(void *actor) {
    u8 *self = (u8 *)actor;
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *animState = work + 0x34;
    u8 *parts = work + 0x48;
    s32 *scriptCb;
    executeMoveCommand(work, 0x2D82, 0);
    if (*(u16 *)(work + 2) & 4) {
        if (gMainWorkspace.v <= 0x10) gMainWorkspace.v = 0x11;
        playSound(0x167);
        setObjectAnimation(sprite, animState, 0xF, 0);
        setEffectBehavior(*(s32 *)(parts + 8), 0);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        scriptCb = (s32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptCb);
    }
}
