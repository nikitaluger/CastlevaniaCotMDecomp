extern void *spawnBudgetedEffect(s32, s32);

/* The spawn-object free-list pointer sits at the end of the game-state block. */
struct GameState { u8 _pad[0x1870]; u32 spawnPool; };
extern struct GameState gMainWorkspace;

/* Spawn one type-0x135 effect/entity object from the shared pool at a 16.16
 * fixed-point position, converting it to whole pixels and storing its two
 * setup parameters. */
/**
 * Spawns one type-0x135 effect object from the shared pool at a 16.16 fixed-point position, converting
 * it to whole pixels and storing its two setup parameters. Returns the new object, or NULL when the
 * pool is exhausted.
 */
void *spawnAttackObject(s32 xFixed, s32 yFixed, u16 param5C, u16 param6C)
{
    u8 *obj;
    s32 xScaled, y;
    s32 pixelX;
    u8 *field;
    obj = (u8 *)spawnBudgetedEffect(gMainWorkspace.spawnPool, 0x135);
    if (obj == 0) return 0;
    xScaled = xFixed;
    if (xScaled < 0) xScaled += 0xFFFF;
    pixelX = xScaled >> 16;
    *(s16 *)(obj + 0x4C) = pixelX;
    y = yFixed;
    if (y < 0) y += 0xFFFF;
    y = y >> 16;
    field = obj + 0x54;
    *(s16 *)field = y;
    field += 8;
    *(u16 *)field = param5C;
    field += 0x10;
    *(u16 *)field = param6C;
    return obj;
}
