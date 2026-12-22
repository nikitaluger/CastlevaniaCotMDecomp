extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 getSpriteFacingSign(void *);
extern void pickRandomBounceVelocity(void *, void *, void *);
extern void sub_080C31E8(void *, void *, s32, void *);
extern void *gMenuScriptCallback;

/**
 * Updates a bouncing menu actor: plays part animation frame 5, and when the animation track ends it
 * picks a random bounce velocity, sets the part's bounce speed from the sprite's facing direction,
 * clears the slot byte and dispatches the menu script callback with argument 1.
 */
void updateBouncingMenuActor(void *actor)
{
    u8 *state;
    void *animHandle;
    u8 *animTrack;
    u8 *part;
    s32 bounceVelocity;
    s16 slotIndex;

    animHandle = *(void **)((u8 *)actor + 0x38);
    state = *(u8 **)((u8 *)actor + 0x3C);
    animTrack = state + 0x34;
    part = state + 0x48;

    setAnimationFrame(animHandle, animTrack, 5, 0);

    do { if (animTrack[0] & 2) {
        s32 facingSign;

        pickRandomBounceVelocity(actor, state + 0x54, state + 0x58);

        facingSign = getSpriteFacingSign(animHandle);
        bounceVelocity = 0xE000;
        if (facingSign < 0) {
            bounceVelocity = 0xA000;
        }
        *(s32 *)(part + 0x20) = bounceVelocity;

        slotIndex = *(s16 *)((u8 *)actor + 0x22);
        ((u8 *)actor)[slotIndex * 2 + 0x17] = 0;

        {
            void **callbackSlot = &gMenuScriptCallback;
            void *stepBase = (u8 *)actor + 0x18;
            void *slotIndexPtr = (u8 *)actor + 0x22;
            sub_080C31E8(stepBase, slotIndexPtr, 1, *callbackSlot);
        }
    } } while (0);
}
