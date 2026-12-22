/* Large shared state block; +0x20 holds the map/tile-query flags. */
struct GameGlobals {
    u8 _0[0x20];
    u32 stateFlags;   /* bit 2: force the query result to 1; bit 1: off-map default */
};
extern struct GameGlobals gMainWorkspace;

/* Per-tile-id 8x8 grid of tile attribute words (y within grid, then x). */
extern u16 gTileAttributeGrid[];

s32 getMetatileAttribute(s32, s32, s32);

/* Return the low 6 bits of the attribute word at bit 0x100 of the map tile
 * under the given 16.16 position; an off-map lookup (-1) falls back to bit 1
 * of the shared state flags, and bit 2 of those flags forces a 1. */
/**
 * Return the low 6 bits of the attribute word for the 8x8 tile under a 16.16 position: bit 0x100 of
 * the grid entry marks a valid attribute. An off-map lookup (-1) falls back to bit 1 of the shared
 * state flags, while bit 2 of those flags forces a 1.
 */
u16 getTileAttribute(s32 map, s32 x, s32 y)
{
    struct GameGlobals *globals;
    s32 tileId;
    u32 result;
    u16 *attributeGrid;

    globals = &gMainWorkspace;
    if (globals->stateFlags & 4) {
        return 1;
    }

    result = getMetatileAttribute(map, x, y);
    if ((s32)result == -1) {
        result = (globals->stateFlags >> 1) & 1;
    } else {
        s32 offset;
        u32 attr;
        tileId = (s32)result;
        attributeGrid = gTileAttributeGrid;
        offset = ((x >> 16) & 7) * 2;
        offset += ((y >> 16) & 7) * 0x10;
        offset += tileId << 7;
        result = *(u16 *)((u8 *)attributeGrid + offset);
        if (result & 0x100) {
            attr = result & 0x3F;
        } else {
            attr = 0;
        }
        result = attr;
    }
    return (u16)result;
}
