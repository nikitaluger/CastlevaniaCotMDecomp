extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 getSpriteFacingSign(void *);
extern void sub_080C31E8(void *, void *, s32, s32);

/* Walk the enemy briefly in its facing direction: clear motion, start the walk
 * animation, and while the frame/counter window lasts set horizontal speed from
 * the facing test; when the animation ends, clear this step and dispatch the next. */
/**
 * Advances a brief enemy walk step in the current facing direction, then clears the script step and
 * dispatches the next callback when the animation ends.
 */
void updateEnemyWalkStep(void *actor)
{
    void *sprite;
    void *body;
    void *animTrack;
    void *poseState;
    s32 frameIndex;
    s32 moveSpeed;
    u32 *scriptCallbacks;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(void **)((u8 *)actor + 0x3C);
    animTrack = (u8 *)body + 0x34;
    poseState = (u8 *)body + 0x48;
    *(s32 *)((u8 *)body + 0x14) = 0;
    *(s32 *)((u8 *)body + 0x10) = 0;
    *(u16 *)((u8 *)poseState + 4) = *(u16 *)((u8 *)poseState + 4) + 1;
    setAnimationFrame(sprite, animTrack, 7, 0);
    frameIndex = *(u8 *)((u8 *)animTrack + 1) - 1;
    if (frameIndex > 0 && (s16)*(u16 *)((u8 *)poseState + 4) <= 0x31) {
        moveSpeed = getSpriteFacingSign(sprite);
        if (moveSpeed > 0)
            moveSpeed = 0x10000;
        else
            moveSpeed = 0xFFFF0000;
        *(s32 *)((u8 *)body + 0x10) = moveSpeed;
    }
    if (2 & *(u8 *)animTrack) {
        *(u8 *)((u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor) + 0x19) = 0;
        scriptCallbacks = (u32 *)0x08671BD0;
        sub_080C31E8((u8 *)actor + 0x18, (u8 *)actor + 0x22, 0, *scriptCallbacks);
    }
}
