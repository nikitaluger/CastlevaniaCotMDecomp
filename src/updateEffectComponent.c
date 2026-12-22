s32 randomSignedOffset(s32);
s32 setAnimationFrame(s32, s32, s32, s32);
s32 sub_08026C7C(s32, s32, s32, s32, s32);
s32 sub_080C31E0(void *, s32);
u8 remainderU8(u8, s32);

/* Entity update: switch the attached component to animation 9, every sixth
 * script-phase tick spawn a small effect at a jittered offset from the
 * component's position, and invoke the entity's +0x24 callback when the
 * animator's 0x2 flag is set. */
/**
 * Per-frame update of an entity's attached effect component: it switches the component's animation
 * track to frame 9, and every sixth script-phase tick spawns a small effect at a jittered offset from
 * the component's fixed-point position. When bit 1 of the animation track is set it also calls the
 * entity's saved +0x24 callback.
 */
void updateEffectComponent(void *entity) {
    s32 sprite = *(s32 *)((u8 *)entity + 0x38);
    u8 *work;
    s32 spawnX;

    work = *(u8 **)((u8 *)entity + 0x3C);
    setAnimationFrame(sprite, (s32)(work + 0x34), 9, 0);
    if (remainderU8(*(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19), 6) == 1) {
        spawnX = randomSignedOffset(0x40000) + *(s32 *)(work + 8);
        sub_08026C7C(spawnX, randomSignedOffset(0x40000) + *(s32 *)(work + 0xC) + 0x100000, 0, 0xFFFF8000, (s32)*(s16 *)(work + 0x1C));
    }
    if (2 & *(u8 *)(work + 0x34)) {
        sub_080C31E0(entity, *(s32 *)((u8 *)entity + 0x24));
    }
}
