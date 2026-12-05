extern u8 gGameStatus[];
extern u16 D_080CFF2A[];
extern void loadTileGfx(u16, s32, s32);

/* Loads the three characters' equipped-item tiles into their VRAM slots.
 * Each slot reads an equipment id from the game state; id 0 uses the blank
 * graphic (0x809A), otherwise D_080CFF2A maps the id to a tile index. */
/* Loads the three characters' equipped-item tiles into their VRAM slots. Each slot reads an equipment id from the game state; id 0 uses the blank graphic (0x809A), otherwise D_080CFF2A maps the id to a tile index. */ void loadEquippedItemTiles(void)
{
  u8 *state = (u8 *) 0x02025368;
  u8 itemId;
  u8 *slot;

  slot = state + 0x306;
  if (*slot != 0)
  {
    loadTileGfx(D_080CFF2A[*slot], 0x80 << 2, 0xA0 << 1);
  }
  else
  {
    loadTileGfx(0x809A, 0x80 << 2, 0xA0 << 1);
  }

  slot = state + 0x307;
  itemId = *slot;
  if (itemId != 0)
  {
    loadTileGfx(D_080CFF2A[itemId], 0x20B, 0xA0 << 1);
  }
  else
  {
    loadTileGfx(0x809A, 0x20B, 0xA0 << 1);
  }

  slot = state + (0xC2 << 2);
  if (*slot != 0)
  {
    loadTileGfx(D_080CFF2A[*slot], 0x216, 0xA0 << 1);
  }
  else
  {
    loadTileGfx(0x809A, 0x216, 0xA0 << 1);
  }
}
