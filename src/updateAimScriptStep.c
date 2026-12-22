s32 objectWithinFocusRadius(void *, s32);
void setSpriteFacingToTarget(void *, s32);
void advanceAimMotionSequence(void *, void *, void *, void *);
void invokeScriptStep(void *, void *, s32);

struct S_02025FF0 { u8 pad[0x3C]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;
extern s32 gScriptCallbackTable;

/* Aim-step script callback: arm the aim controller and refresh the companion's
 * direction, then, when a global flag is set and the entity is near the player
 * (or its animation flag is set), reset the script step and dispatch the
 * script handler. */
/**
 * Aim-step script callback: enables the aim controller, advances the aim/motion sequence and points
 * the sprite at the target, then, when the focus flag is set and the entity is within 7.0 of the focus
 * point (or its animation flag is set), clears the current script step and dispatches the script
 * handler.
 */
void updateAimScriptStep(void *entity) {
    u8 *self = (u8 *)entity;
    void *sprite = *(void **)(self + 0x38);
    u8 *scriptState = *(u8 **)(self + 0x3C);
    u8 *animInfo = scriptState + 0x34;
    u8 *aimCtrl = scriptState + 0x48;
    s32 *callbackTable;

    aimCtrl[0x11] = 1;
    advanceAimMotionSequence(sprite, animInfo, scriptState, aimCtrl);
    setSpriteFacingToTarget(sprite, *(s32 *)(scriptState + 0x08));

    if (gMainWorkspace.w != 0) {
        if (objectWithinFocusRadius(scriptState, 0x700000) != 0 || (*(u16 *)scriptState & 2)) {
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
            callbackTable = &gScriptCallbackTable;
            invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
        }
    }
}
