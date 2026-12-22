struct S_02025FF0_1874 {
    u8 _0x000[0x1874];
    u32 parent;
};
extern struct S_02025FF0_1874 gMainWorkspace;

void *spawnBudgetedEffect(u32, s32);

/* Spawn a 0xD3-byte object from the shared pool at a 16.16 fixed-point
 * position and store its three setup parameters. */
/**
 * Spawns one 0xD3-byte effect object from the shared pool at a 16.16 fixed-point position, converts
 * the coordinates to whole pixels and stores the three setup parameters. Returns the new object, or
 * NULL when the pool is exhausted.
 */
void *spawnFixedPointEffectD3(s32 xFixed, s32 yFixed, s32 param5C, s32 param6C, u16 param7C)
{
    void *effect;
    s32 xAdjusted;
    s32 yAdjusted;
    s32 x;
    s32 y;

    effect = spawnBudgetedEffect(gMainWorkspace.parent, 0xD3);
    if (effect == 0) {
        return 0;
    }

    xAdjusted = xFixed;
    if (xAdjusted < 0) {
        xAdjusted += 0xFFFF;
    }
    x = xAdjusted >> 16;
    *(s16 *)((u8 *)effect + 0x4C) = x;

    yAdjusted = yFixed;
    if (yAdjusted < 0) {
        yAdjusted += 0xFFFF;
    }
    y = yAdjusted >> 16;
    *(s16 *)((u8 *)effect + 0x54) = y;

    *(s32 *)((u8 *)effect + 0x5C) = param5C;
    *(s32 *)((u8 *)effect + 0x6C) = param6C;
    *(u16 *)((u8 *)effect + 0x7C) = param7C;

    return effect;
}
