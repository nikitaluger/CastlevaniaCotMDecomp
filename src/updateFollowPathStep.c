struct GameGlobals { u8 _0[0x174C]; u32 playerX; u32 playerY; };
extern struct GameGlobals gMainWorkspace;
void updateFollowPath(void *, void *, u32, u32);
void invokeScriptStep(void *, void *, u32);

/* Drive a bounded follow controller toward the player; when its turn timer
 * expires (bit 2 of the controller's direction flags), reset its travel
 * limits and motion rates and move on to the next script step. */
/**
 * Drives a bounded follow controller toward the player. When the controller reports it hit its turn
 * limit (dirFlags bit 2), it clears the travel limits and motion rates and advances the actor to the
 * next script step.
 */
void updateFollowPathStep(void *arg0) {
    u8 *actor = (u8*)arg0;
    u8 *workState = *(u8 **)(actor + 0x3C);
    u8 *pathBody = workState + 0xA8;
    u8 *pathState = workState + 0xDC;
    u32 *handlers;
    updateFollowPath(pathBody, pathState, gMainWorkspace.playerX, gMainWorkspace.playerY);
    if (4 & *(u16*)(workState + 0xF4)) {
        *(u32*)(pathState + 8) = 0;
        *(u32*)(pathState + 0xC) = 0x30000;
        *(u32*)(pathState + 0x10) = 0x2000;
        *(u32*)(pathState + 0x14) = 0x200;
        *(u8*)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        handlers = (u32*)0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *handlers);
    }
}
