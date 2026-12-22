extern void *spawnBudgetedEffect(s32, s32);

struct S_02025FF0_1870 { u8 _p[0x1870]; u32 v; };
extern struct S_02025FF0_1870 gMainWorkspace;

/* Spawn one type-0x138 effect/entity object from the shared pool at a 16.16
 * fixed-point position, then store its three setup parameters. */
/**
 * Spawns one type-0x138 effect object from the shared pool at a 16.16 fixed-point position, converts
 * X/Y to screen pixels and stores the velocity pair and an extra setup parameter on it.
 */
void *spawnType138Effect(s32 xFixed, s32 yFixed, u16 velX, s32 velY, u16 extraParam) {
    void *object;
    s32 xScaled, yScaled;
    s32 x, y;
    object = spawnBudgetedEffect(gMainWorkspace.v, 0x138);
    if (object == 0) return 0;
    xScaled = xFixed;
    if (xScaled < 0) xScaled += 0xFFFF;
    x = xScaled >> 16;
    *(s16 *)((u8 *)object + 0x4C) = x;
    yScaled = yFixed;
    if (yScaled < 0) yScaled += 0xFFFF;
    y = yScaled >> 16;
    *(s16 *)((u8 *)object + 0x54) = y;
    *(u16 *)((u8 *)object + 0x5C) = velX;
    *(s32 *)((u8 *)object + 0x6C) = velY;
    *(u16 *)((u8 *)object + 0x7C) = extraParam;
    return object;
}
