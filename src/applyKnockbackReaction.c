void setSpriteFlipForDirection(s32, s32);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

/* Knock-back reaction: copy the launch velocity at self+0x6C into the target's
 * x velocity, set the sprite's animation step left/right from its sign, then
 * advance the object's part script (same tail as the other part updates). */
/**
 * Knock-back reaction for an actor part. Copies the stored launch velocity into the target's x
 * velocity, flips the sprite and sets its animation step from the velocity's sign, then clears and
 * advances the part's script step and dispatches the next script callback.
 */
void applyKnockbackReaction(void *actor) {
    u8 *actorBytes = (u8 *)actor;
    s32 gfxObject = *(s32 *)(actorBytes + 0x38);
    u8 *target = *(u8 **)(actorBytes + 0x3C);
    u8 *animState = target + 0x48;
    s32 *callbackTable;
    u8 *partState;
    s32 velocity;
    s32 launchSpeed;
    launchSpeed = *(s32 *)(actorBytes + 0x6C);
    *(s32 *)(target + 0x10) = launchSpeed;
    setSpriteFlipForDirection(gfxObject, launchSpeed);
    velocity = *(s32 *)(target + 0x10);
    *(s32 *)(animState + 4) = (velocity < 0) ? 0xC00 : 0xFFFFF400;
    *(u8 *)(actorBytes + *(s16 *)(actorBytes + 0x22) * 2 + 0x19) = 0;
    callbackTable = (s32 *)0x08671BB0;
    partState = actorBytes + 0x18;
    invokeScriptStep(partState, actorBytes + 0x22, *callbackTable);
    *(u8 *)(actorBytes + *(s16 *)(actorBytes + 0x22) * 2 + 0x19) += 1;
    partState = partState + *(s16 *)(actorBytes + 0x22) * 2;
    sub_080C31E0(actorBytes, *(void **)(*(u32 *)(actorBytes + 0x14) + *(u8 *)partState * 4));
}
