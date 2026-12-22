struct S_02025FF0 { u8 _0x000[0x1870]; u32 v; };
extern struct S_02025FF0 gMainWorkspace;
extern void *spawnBudgetedEffect(u32, s32);

/* Spawn one type-0x167 effect/entity object from the shared pool at a 16.16
 * fixed-point position, then store its three setup parameters. */
/**
 * Spawns one type-0x167 effect object from the shared pool at a 16.16 fixed-point position, converts
 * X/Y to screen pixels and stores three setup parameters at offsets 0x7C, 0x8C and 0x74.
 */
void *spawnType167Effect(s32 xFixed, s32 yFixed, s32 param7C, s32 param8C, u16 param74) {
    void *object;
    s32 xScaled, yScaled;
    s32 x, y;
    object = spawnBudgetedEffect(gMainWorkspace.v, 0x167);
    if (object == 0) return 0;
    xScaled = xFixed;
    if (xScaled < 0) xScaled += 0xFFFF;
    x = xScaled >> 16;
    *(s16 *)((u8 *)object + 0x4C) = x;
    yScaled = yFixed;
    if (yScaled < 0) yScaled += 0xFFFF;
    y = yScaled >> 16;
    *(s16 *)((u8 *)object + 0x54) = y;
    *(s32 *)((u8 *)object + 0x7C) = param7C;
    *(s32 *)((u8 *)object + 0x8C) = param8C;
    *(u16 *)((u8 *)object + 0x74) = param74;
    return object;
}
