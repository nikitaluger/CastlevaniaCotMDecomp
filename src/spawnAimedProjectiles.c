extern s32 spawnEffectForLayer(s32, s32, u16);
extern void sub_08005E80(u16);
extern void *spawnBudgetedEffect(s32, s32);
extern void sub_080C31E0(void *, s32);

/* Plays a sound, works out the aim direction from the camera target, then
 * spawns four projectiles at the entity's position, tagging each with that
 * direction and its slot index before advancing the script state. */
/**
 * Plays the attack sound, works out the aim direction from the entity's position and spawns four
 * projectiles from the active object pool, tagging each with the owner, position, direction and slot
 * index, then hands control to the entity's next script function.
 */
void spawnAimedProjectiles(u8 *entity) {
    u8 *motion = *(u8 **)(entity + 0x3C);
    u32 *poolHead;
    u32 slot;
    s32 aimDirection;
    aimDirection = spawnEffectForLayer(*(s32 *)(motion + 8), *(s32 *)(motion + 0xC), 8);
    sub_08005E80(0x83);
    slot = 0;
    poolHead = (u32 *)0x02027860;
    while ((s32)slot <= 3) {
        void *effect = spawnBudgetedEffect(*poolHead, 0x15F);
        if (effect != 0) {
            u8 ownerId = *(entity + 0x4C);
            *(u8 *)((u8 *)effect + 0x4C) = ownerId;
            *(s32 *)((u8 *)effect + 0x5C) = *(s32 *)(motion + 8);
            *(s32 *)((u8 *)effect + 0x6C) = *(s32 *)(motion + 0xC);
            {
                u8 *tag = (u8 *)effect + 0x80;
                *tag = (u8)aimDirection;
                tag -= 4;
                *tag = (u8)slot;
            }
        }
        slot++;
    }
    sub_080C31E0(entity, *(s32 *)(entity + 0x24));
}
