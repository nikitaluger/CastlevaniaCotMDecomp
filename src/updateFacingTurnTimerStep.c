extern s32 scaleByRandom(s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 getSpriteFacingSign(void *);
extern void sub_080C31E8(void *, void *, s32, s32);
extern s32 gScriptStepCallbacks;

/* Decrements a timer; on expiry, nudges the facing flag toward the target X
 * and restarts the timer with a random delay before firing a script event. */
/**
 * Decrements a facing-turn timer; when it expires, flips the actor's facing toward the target X
 * position and restarts the timer with a random delay before triggering the next script step.
 */
void updateFacingTurnTimerStep(void *actor) {
    void *sprite;
    u8 *body;
    u8 *animData;
    u8 *moveState;
    void *unusedActor = actor;
    s32 remaining;
    s32 *scriptStep;
    u8 stepIndex;
    s32 delay;
    sprite = *((void **)((u8 *)actor + 0x38));
    body = *((u8 **)((u8 *)actor + 0x3C));
    animData = body + 0x34;
    moveState = body + 0x48;
    setAnimationFrame(sprite, animData, 7, 0);
    remaining = (*(u16 *)(moveState + 0x0E)) - 1;
    *(u16 *)(moveState + 0x0E) = (u16)remaining;
    if ((s32)((u16)remaining << 16) < 0) {
        if (getSpriteFacingSign(sprite) < 0) {
            if (*(s32 *)(body + 0x08) < (*(s32 *)(body + 0x48) + (s32)0xFFE00000)) {
                *(u16 *)((u8 *)sprite + 2) = *(u16 *)((u8 *)sprite + 2) | 0x10;
            }
        } else if (*(s32 *)(body + 0x08) > (*(s32 *)(body + 0x48) + 0x200000)) {
            *(u16 *)((u8 *)sprite + 2) = *(u16 *)((u8 *)sprite + 2) & 0xFFEF;
        }
        delay = scaleByRandom(0x3D) + 0x78;
        stepIndex = 0;
        *(u16 *)(moveState + 0x0E) = (u16)delay;
        *(((u8 *)actor) + (*(s16 *)((u8 *)actor + 0x22)) * 2 + 0x19) = stepIndex;
        scriptStep = &gScriptStepCallbacks;
        sub_080C31E8((u8 *)actor + 0x18, (u8 *)actor + 0x22, 0, *scriptStep);
    }
}
