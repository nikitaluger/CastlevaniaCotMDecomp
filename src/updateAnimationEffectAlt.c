void setAnimationFrame(s32, void *, s32, s32);
void spawnOffsetEffect(s32, void *, s32);
void sub_080C31E0(void *, s32);

/**
 * Per-frame handler for an entity's attack animation: plays frame 0x1B and
 * spawns the effects attached to particular frames, and once the animation
 * ends spawns the last two effects and calls the entity's next state handler
 * (the function pointer at entity+0x24).
 */
void updateAnimationEffectAlt(void *entity)
{
    u8 *animationFlags;
    s32 frameIndex;
    s32 sprite;
    void *work;
    void *animation;

    sprite = *(s32 *)((s8 *)entity + 0x38);
    work = *(void **)((s8 *)entity + 0x3C);
    animationFlags = (u8 *)((s8 *)work + 0x34);
    animation = work + 0x34;
    *(s32 *)((s8 *)work + 0x14) = 0;
    *(s32 *)((s8 *)work + 0x10) = 0;
    setAnimationFrame(sprite, animation, 0x1B, 0);
    if (*(s32 *)((s8 *)animation + 4) == 1) {
        frameIndex = *(u8 *)((s8 *)animation + 1) - 1;
        switch (frameIndex) {
        case 2:
            spawnOffsetEffect(sprite, work, 0);
            break;
        case 3:
            spawnOffsetEffect(sprite, work, 1);
            spawnOffsetEffect(sprite, work, 2);
            break;
        }
    }
    if (2 & (*animationFlags)) {
        spawnOffsetEffect(sprite, work, 3);
        spawnOffsetEffect(sprite, work, 4);
        sub_080C31E0(entity, *(s32 *)((s8 *)entity + 0x24));
    }
}
