extern s32 getAngleFromDelta(s32, s32);
extern void setPolarOffset(void *, s32, s32);
extern void startScriptStep(void *, void *, s32);

struct GameState { u8 _pad[0x174C]; u32 targetX; u32 targetY; };
extern struct GameState gMainWorkspace;

/* Aiming step: at script step 3, point the work at the tracked target position
 * (the camera target at game state +0x174C/+0x1750) and set its velocity to
 * 1.25 pixels per frame, then clear the step byte and advance the script. */
void sub_080AE030(u8 *self) {
    u8 *work = *(u8 **)(self + 0x3C);
    s32 dy, dx;
    s32 heading;
    s32 *scriptCb;

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 3) {
        dy = gMainWorkspace.targetY - *(s32 *)(work + 0xC);
        dx = gMainWorkspace.targetX - *(s32 *)(work + 8);
        heading = getAngleFromDelta(dy, dx);
        setPolarOffset(work, heading, 0x14000);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        scriptCb = (s32 *)0x08671BB0;
        startScriptStep(self + 0x18, self + 0x22, *scriptCb);
    }
}
