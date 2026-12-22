struct S_02025FF0 { u8 _0x000[0x1870]; u32 v; };
extern struct S_02025FF0 gMainWorkspace;

void *spawnBudgetedEffect(u32, s32);

/* Spawn one type-0x126 effect/entity object from the shared pool at a 16.16
 * fixed-point position, then store its three setup parameters. */
void *spawnEffectAtFixedCoords(s32 xFixed, s32 yFixed, s32 velX, s32 velY, u16 extraParam) {
    void *object;
    s32 xRounded;
    s32 yRounded;
    s32 xPixel, y;

    object = spawnBudgetedEffect(gMainWorkspace.v, 0x126);
    if (object == 0) {
        return 0;
    }

    xRounded = xFixed;
    if (xRounded < 0) {
        xRounded += 0xFFFF;
    }
    xPixel = xRounded >> 16;
    *(s16 *)((u8 *)object + 0x4C) = xPixel;

    yRounded = yFixed;
    if (yRounded < 0) {
        yRounded += 0xFFFF;
    }
    y = yRounded >> 16;
    *(s16 *)((u8 *)object + 0x54) = y;

    *(s32 *)((u8 *)object + 0x5C) = velX;
    *(s32 *)((u8 *)object + 0x6C) = velY;
    *(u16 *)((u8 *)object + 0x7C) = extraParam;

    return object;
}
