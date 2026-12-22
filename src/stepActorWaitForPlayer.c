/*
 * Actor script step: play animation 0 and, once the actor is inside the room
 * bounds and close to the player (within 96 units horizontally, 64 vertically),
 * clear the step counter and advance the script.
 */
void setAnimationFrame(s32, s32, s32, s32);
s32 isObjectInView(s32, s32, s32, s32, s32, s32);  /* is a box inside the room bounds */
s32 absXFromFocus(s32);  /* |player X - x| */
s32 absYFromFocus(s32);  /* |player Y - y| */
void invokeScriptStep(void *, void *, s32);

/**
 * Actor script step that keeps the actor on animation frame 0 and, once it is inside the room bounds
 * and within 96 units horizontally and 64 vertically of the player, clears the step counter and runs
 * the current script callback.
 */
void stepActorWaitForPlayer(void *actor)
{
    void *motion;
    s32 sprite;
    s32 *stepCallback;
    sprite = *(s32 *)((s8 *)actor + 0x38);
    motion = *(void **)((s8 *)actor + 0x3C);
    setAnimationFrame(sprite, (s32)((s8 *)motion + 0x34), 0, 0);
    if ((isObjectInView(*(s32 *)((s8 *)motion + 8), *(s32 *)((s8 *)motion + 0xC), 0, 0, 0, 0) == 1) && (absXFromFocus(*(s32 *)((s8 *)motion + 8)) <= 0x600000) && (absYFromFocus(*(s32 *)((s8 *)motion + 0xC)) <= 0x400000))
    {
        *(s8 *)((s8 *)((*(s16 *)((s8 *)actor + 0x22) * 2) + actor) + 0x19) = 0;
        stepCallback = (s32 *)0x08671BB0;
        invokeScriptStep((s8 *)actor + 0x18, (s8 *)actor + 0x22, *stepCallback);
    }
}
