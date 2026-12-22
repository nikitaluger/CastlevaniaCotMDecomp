extern void advanceMotion(void *, s32);
extern void spawnEffectAt(s32, s32, s32);
extern void sub_080C31E0(void *, s32);

/* Falling sparkle: recolour the sprite (it blinks palette 14 once the effect
 * is about to end), integrate the motion with gravity after a per-spawn
 * delay, emit a small sparkle every 8 frames and one last one 30 frames
 * later, then advance the entity's state. */
/* Falling sparkle: recolour the sprite (it blinks palette 14 once the effect is about to end), integrate the motion with gravity after a per-spawn delay, emit a small sparkle every 8 frames and one last one 30 frames later, then advance the entity's state. */ void updateFallingSparkle(u8 *entity)
{
    u16 *spriteAttr = *(u16 **)(entity + 0x38);
    u8 *motion = *(u8 **)(entity + 0x3C);
    u32 startFrame;

    if (entity[*(s16 *)(entity + 0x22) * 2 + 0x19] & 2)
        *spriteAttr = (*spriteAttr & 0xFFF) | 0xE000;
    else
        *spriteAttr = (*spriteAttr & 0xFFF) | ((*(u16 *)(motion + 0x22) + 8) << 12);

    startFrame = entity[0x6C] * 3;
    if (entity[*(s16 *)(entity + 0x22) * 2 + 0x19] >= startFrame)
    {
        advanceMotion(motion, 0x16C1);
        *(u32 *)(entity + 0x4C) = *(u32 *)(motion + 8);
        *(u32 *)(entity + 0x5C) = *(u32 *)(motion + 0xC);
        if (entity[*(s16 *)(entity + 0x22) * 2 + 0x19] == startFrame + 0x1E)
        {
            spawnEffectAt(*(s32 *)(motion + 8), *(s32 *)(motion + 0xC) + 0x50000, 8);
            sub_080C31E0(entity, *(s32 *)(entity + 0x24));
        }
        else if ((entity[*(s16 *)(entity + 0x22) * 2 + 0x19] & 7) == 0)
        {
            spawnEffectAt(*(s32 *)(motion + 8), *(s32 *)(motion + 0xC) + 0x50000, 8);
        }
    }
}
