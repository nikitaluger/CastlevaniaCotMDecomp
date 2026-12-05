extern void decompressToVram(u32 *arg0, void *arg1);
extern volatile int postDisplaySprite(void *a, void *b, void *c, u32 d, u32 e);
extern volatile int postVramFill(void *a, void *b, void *c, u32 d, u32 e);
extern u8 gGameStatus[];
extern s8 gMenuState[];
extern u32 D_0866CFEC[];
extern u32 D_0866D03C[];

/* Loads a room's compressed tiles and palette when its flag is set in the map
 * state, otherwise queues a VRAM clear. */
/* Loads a room's compressed tiles/palette when its map flag is set, else queues a VRAM clear. */ void loadRoomTilesOrClearVram(void)
{
  int rowBias;
  int listKey;
  s32 column;
  s8 row;
  s32 off;
  s32 gfxColumn;
  s32 gfxOffset;
  s32 paletteColumn;
  s32 paletteOffset;
  u8 *state = gGameStatus;
  u8 *roomFlags;
  u8 *gfxTable;
  u8 *paletteTable;
  listKey = 0xFA;
  column = gMenuState[listKey];
  row = gMenuState[0xF9];
  rowBias = (((row + 1) & 1) * 10) - 1;
  off = column + rowBias;
  roomFlags = state + 0x30C;
  if (roomFlags[off] != 0)
  {
    gfxTable = (u8 *)D_0866CFEC;
    gfxColumn = column - 1;
    gfxOffset = gfxColumn * 4;
    gfxOffset += row * 40;
    decompressToVram(*(u32 **)(gfxTable + gfxOffset), (void *)0x0600D300);
    listKey = 1;
    postDisplaySprite((void *)listKey, (void *)0x0600D300, (void *)0x0600C300, 0xC00, 0x10);
    paletteTable = (u8 *)D_0866D03C;
    paletteColumn = gMenuState[0xFA] - listKey;
    paletteOffset = paletteColumn * 4;
    paletteOffset += gMenuState[0xF9] * 40;
    postDisplaySprite((void *)listKey, (void *)(*(u32 **)(paletteTable + paletteOffset)), (void *)0x050000E0, 0x20, 0x10);
  }
  else
  {
    postVramFill((void *)1, (void *)0, (void *)0x0600C300, 0xC00, 0x10);
  }
}
