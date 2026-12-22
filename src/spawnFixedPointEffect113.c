struct S_02025FF0 {
    u8 _0x000[0x1870];
    u32 v;
};
extern struct S_02025FF0 gMainWorkspace;

void *spawnBudgetedEffect(u32, s32);

/* Spawn one type-0x113 effect/entity object from the shared pool at a 16.16
 * fixed-point position, then store its three setup parameters. */
/**
 * Spawns one type-0x113 effect object from the shared effect pool at a 16.16 fixed-point position,
 * converting the coordinates to screen space and storing three setup parameters on the new object.
 * Returns the object, or NULL when the pool is exhausted.
 */
void *spawnFixedPointEffect113(s32 xFixed, s32 yFixed, s32 param5C, s32 param6C, u16 param7C)
{
    void *obj;
    s32 xAdjusted;
    s32 yAdjusted;
    s32 x, y;

    obj = spawnBudgetedEffect(gMainWorkspace.v, 0x113);
    if (obj == 0) {
        return 0;
    }

    xAdjusted = xFixed;
    if (xAdjusted < 0) {
        xAdjusted += 0xFFFF;
    }
    x = xAdjusted >> 16;
    *(s16 *)((u8 *)obj + 0x4C) = x;

    yAdjusted = yFixed;
    if (yAdjusted < 0) {
        yAdjusted += 0xFFFF;
    }
    y = yAdjusted >> 16;
    *(s16 *)((u8 *)obj + 0x54) = y;

    *(s32 *)((u8 *)obj + 0x5C) = param5C;
    *(s32 *)((u8 *)obj + 0x6C) = param6C;
    *(u16 *)((u8 *)obj + 0x7C) = param7C;

    return obj;
}
