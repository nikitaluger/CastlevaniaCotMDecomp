extern s32 randomSignedOffset(s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void stepAnimationTrack(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Entity update: advance the animation.  When its flag byte has bit 1 set
 * (the animation finished), give the sub-struct at actor+0x48 a random upward
 * speed, switch to animation 5, nudge the actor's x position left or right by
 * 0x200000 according to the gfx facing flag, set otherObj+1 to 5, clear the
 * local state and advance to the next state. */
/**
 * Per-frame update for a script-driven object: advances its animation track and, when the animation
 * finishes, applies the step's effect (random vertical speed, animation frame 5, a horizontal nudge of
 * +/-0x200000 following the sprite's X-flip bit). It then updates the collision target, clears the
 * step's byte and dispatches the script completion callback.
 */
void updateScriptedAnimationObject(void *entity)
{
    u8 *entityPtr = entity;
    u8 *sprite = *(u8 **)(entityPtr + 0x38);
    u8 *workState = *(u8 **)(entityPtr + 0x3C);
    u8 *anim = workState + 0x34;
    u8 *stepState = workState + 0x48;

    stepAnimationTrack(sprite, anim);
    if (anim[0] & 2) {
        *(s32 *)(stepState + 0x10) = randomSignedOffset(0x8000) + 0x10000;
        setAnimationFrame(sprite, anim, 5, 1);
        {
            s32 xPos = *(s32 *)(workState + 8);
            if (*(u16 *)(sprite + 2) & 0x10) {
                *(s32 *)(workState + 8) = xPos + 0xFFE00000;
            } else {
                *(s32 *)(workState + 8) = xPos + 0x00200000;
            }
        }
        {
            u8 *collisionTarget = *(u8 **)(workState + 0x28);
            s32 clearedValue = 0;
            collisionTarget[1] = 5;
            *(u8 *)(entityPtr + *(s16 *)(entityPtr + 0x22) * 2 + 0x19) = clearedValue;
        }
        {
            s32 *callbackSlot = (s32 *)0x08671BB0;
            invokeScriptStep(entityPtr + 0x18, entityPtr + 0x22, *callbackSlot);
        }
    }
}
