void setAnimationFrame(s32, void *, s32, s32);
void sub_0802DEA8(s32, void *, s32);
void sub_080C31E0(void *, s32);

/* Plays animation frame 0xB and spawns effects around the entity at fixed
 * points in the animation; at animation end it spawns the last two effects and
 * switches to the next script state. */
/**
 * Per-frame handler for an entity's effect-burst animation: clears the effect velocities, plays
 * animation frame 0xB and spawns effect objects at fixed points of the animation; when the animation
 * finishes it spawns the last two effects and calls the entity's next script-state handler.
 */
void updateAnimationEffects(void *entity)
{
    s32 frameIndex;
    s8 *animState;
    s32 sprite;
    void *work;
    u8 *animFlags;
    s32 *nextState;
    void *animator;

    sprite = *(s32 *)((s8 *)entity + 0x38);
    work = *(void **)((s8 *)entity + 0x3C);
    animFlags = (u8 *)((s8 *)work + 0x34);
    animator = work + 0x34;
    *(s32 *)((s8 *)work + 0x10) = (*(s32 *)((s8 *)work + 0x14) = 0);
    setAnimationFrame(sprite, animator, 0xB, 0);
    animState = (s8 *)(work + 0x34);
    if (*(s32 *)(animState + 4) == 1) {
        frameIndex = *(u8 *)((s8 *)animator + 1) - 1;
        switch (frameIndex) {
        case 2:
            sub_0802DEA8(sprite, work, 0);
            break;
        case 3:
            sub_0802DEA8(sprite, work, 1);
            sub_0802DEA8(sprite, work, 2);
            break;
        }
    }
    if (2 & (*animFlags)) {
        sub_0802DEA8(sprite, work, 3);
        sub_0802DEA8(sprite, work, 4);
        sub_080C31E0(entity, *(nextState = (s32 *)((s8 *)entity + 0x24)));
    }
}
