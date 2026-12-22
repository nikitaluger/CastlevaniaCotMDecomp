extern s32 checkActorViewBounds(void *, void *);
extern void checkRoomEntryTransition(void *, void *, void *, void *);
extern void executeMoveCommand(void *, s32, s32);
extern void stepAnimationTrack(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* When the sprite/work hit-test is not active, refresh the pose from the
 * action table, play sound 0x16C1, start the animation, and — if the sprite's
 * state at +0x28 is 8 — clear the current script step and advance it. */
/**
 * Per-frame update of one actor part while it is inside the camera view. Runs the room-transition
 * check, movement command and animation step, then when the view state at +0x28 is 8 clears the
 * current script step and advances the part's script.
 */
void updateActorPartPose(void *actor) {
    void *actorCopy;
    void *gfxObject;
    void *target;
    void *animState;
    void *spriteData;
    s32 *callbackTable;
    actorCopy = actor;
    gfxObject = *(void **)((u8 *)actor + 0x38);
    target = *(void **)((u8 *)actor + 0x3C);
    spriteData = (u8 *)target + 0x34;
    animState = (u8 *)target + 0x48;
    if (checkActorViewBounds(gfxObject, target) != 1) {
        checkRoomEntryTransition(target, gfxObject, animState, (void *)0x080CEBD8);
        executeMoveCommand(target, 0x16C1, 0);
        stepAnimationTrack(gfxObject, spriteData);
        if (*(u16 *)((u8 *)gfxObject + 0x28) == 8) {
            *(u8 *)((u8 *)actor + *(s16 *)((u8 *)actor + 0x22) * 2 + 0x19) = 0;
            callbackTable = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *callbackTable);
        }
    }
}
