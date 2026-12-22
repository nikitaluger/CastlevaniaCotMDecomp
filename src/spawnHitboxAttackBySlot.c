extern s32 gScriptCallbackTable;

s32 scaleByRandom(s32);
s32 randomSignedOffset(s32);
void spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
void createEffectObject(s32, s32, s32, s32, s32, s32);
void invokeScriptStep(u8 *, u8 *, s32);
u8 remainderU8(u8, s32);

/* Spawns an attack from the entity's hitbox sub-object according to its slot
 * state (taken mod 6): state 1 fires a burst through spawnJitteredParticles, state 2
 * creates a projectile through createEffectObject; the slot counter is reset once it
 * passes 60. */
void spawnHitboxAttackBySlot(u8 *self)
{
    s32 zero;
    u8 *obj;

    obj = *(u8 **)(self + 0x3C);
    zero = 0;
    *(s32 *)(obj + 0x10) = zero;
    *(s32 *)(obj + 0x14) = 0x8000;

    if (remainderU8(*(self + *(s16 *)(self + 0x22) * 2 + 0x19), 6) == 1)
    {
        spawnJitteredParticles(1, 1, *(s32 *)(obj + 8), *(s32 *)(obj + 0x0C) + 0x80000, 0xE0000, 0x80000);
    }

    if (remainderU8(*(self + *(s16 *)(self + 0x22) * 2 + 0x19), 6) == 2)
    {
        s32 spawnX;
        s32 spawnY;
        s32 velX;
        s32 velY;

        spawnX = *(s32 *)(obj + 8) + randomSignedOffset(0xA0000);
        spawnY = *(s32 *)(obj + 0x0C) + scaleByRandom(0x40000) + 0x180000;
        velX = randomSignedOffset(0x20000);
        velY = randomSignedOffset(0x20000) + 0xFFFF8000;
        createEffectObject(spawnX, spawnY, velX, velY, (s32)(s16)scaleByRandom(4), 1);
    }

    {
        s32 slotOff;
        u8 *slot;
        s32 *argTable;

        slotOff = (*(s16 *)(self + 0x22)) * 2;
        slot = (u8 *)(slotOff + (s32)self);
        if (*(slot + 0x19) > 0x3C)
        {
            *(slot + 0x19) = (u8)zero;
            argTable = &gScriptCallbackTable;
            invokeScriptStep(self + 0x18, self + 0x22, *argTable);
        }
    }
}
