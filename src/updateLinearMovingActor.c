struct GameState_79F50 {
    u8 _0[0x10];
    u32 f10;
    u8 _1[0x14ED - 0x14];
    u8 f14ED;
    u8 _2[0x173A - 0x14EE];
    u8 f173A;
    u8 _3[0x18C2 - 0x173B];
    u16 w;
};
extern struct GameState_79F50 gMainWorkspace;
extern s32 stepDelayTimer(void *, s32);
extern s32 cullOffscreenEntity(void *, void *);
extern s32 checkGlobalStateChange();
extern void sub_0806D588(void *, void *);
extern void _call_via_r1(void *, s32);

/* Moving-object update: gate on global flags, integrate velocity into the
 * position, copy global sprite flags, tick a delayed script, align the
 * sprite, then bail via the state-change handler or the bounds check. */
/**
 * Updates a linearly moving actor: integrates velocity into position, copies global sprite flags,
 * ticks its delay timer, aligns the sprite, then despawns via its handler or culls offscreen based on
 * room and bounds state.
 */
void updateLinearMovingActor(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *mover;
    u8 *motion;
    u8 *sprite;
    struct GameState_79F50 *gameState;
    mover = *(u8 **)(self + 0x6C);
    motion = mover + 4;
    sprite = *(u8 **)(self + 0x38);
    if (checkGlobalStateChange(self, sprite, motion) == 0) {
        *(s32 *)(mover + 4) = *(s32 *)(mover + 4) + *(s32 *)(motion + 8);
        *(s32 *)(motion + 4) = *(s32 *)(motion + 4) + *(s32 *)(motion + 0x0C);
        gameState = &gMainWorkspace;
        {
            u16 w = gMainWorkspace.w;
            *(u16 *)sprite = w;
        }
        stepDelayTimer((void *)(mover + 0x20), (s32)sprite);
        sub_0806D588(sprite, motion);
        if (gameState->f173A == 0x1C || (gameState->f14ED == 0 && gameState->f10 != 0)) {
            _call_via_r1(self, *(s32 *)(self + 0x24));
            return;
        }
        cullOffscreenEntity(self, sprite);
    }
}
