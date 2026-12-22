extern void *spawnBudgetedEffect(s32, s32);

struct S_02025FF0_1870 { u8 _p[0x1870]; u32 v; };
extern struct S_02025FF0_1870 gMainWorkspace;

/* Spawn one type-0xA8 effect/entity object from the shared pool at a 16.16
 * fixed-point position, then store its three setup parameters. */
/**
 * Spawns one kind-0xA8 effect object from the shared budgeted pool at a 16.16 fixed-point position,
 * storing the truncated pixel X/Y and three setup parameters (0x5C, 0x64, 0x6C) on it. Returns the new
 * object, or NULL when no pool slot was available.
 */
void *spawnKindA8Effect(s32 xFixed, s32 yFixed, u16 param5C, s32 param6C, u16 param64) {
    void *effect;
    s32 xScaled, yScaled;
    s32 x, y;
    effect = spawnBudgetedEffect(gMainWorkspace.v, 0xA8);
    if (effect == 0) return 0;
    xScaled = xFixed;
    if (xScaled < 0) xScaled += 0xFFFF;
    x = xScaled >> 16;
    *(s16 *)((u8 *)effect + 0x4C) = x;
    yScaled = yFixed;
    if (yScaled < 0) yScaled += 0xFFFF;
    y = yScaled >> 16;
    *(s16 *)((u8 *)effect + 0x54) = y;
    *(u16 *)((u8 *)effect + 0x5C) = param5C;
    *(s32 *)((u8 *)effect + 0x6C) = param6C;
    *(u16 *)((u8 *)effect + 0x64) = param64;
    return effect;
}
