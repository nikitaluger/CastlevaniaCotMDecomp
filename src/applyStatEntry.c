extern void seedRng(s32);
extern void recalcStats(void *);

struct Entry {
  u8 b0, b1;
  u8 pad2[0xA];
  u8 bC, bD, bE, bF, b10, b11, b12, b13, b14, b15;
  u16 h16;
  u8 b18;
};
extern u8 gStatEntries[];

struct S25368 {
  u8 _0[0x94];
  u8 f94, f95;
  u8 _96[0x2D8 - 0x96];
  u8 f2D8;
  u8 _2D9[0x2FC - 0x2D9];
  u16 f2FC;
  u8 _2FE[0x304 - 0x2FE];
  u8 f304, f305;
  u8 _306[0x3C7 - 0x306];
  u8 f3C7, f3C8, f3C9, f3CA, f3CB, f3CC, f3CD, f3CE;
};
extern struct S25368 gGameStatus;

struct S_02025FF0 { u8 _0[0x0A]; u8 bA; u8 _B[5]; s32 w10; };
extern struct S_02025FF0 gMainWorkspace;

/* Copies the parameter entry selected by a 4-bit index in the word just before
 * the stat block from gStatEntries into the player's stats, recomputes derived
 * stats, then sets global flags and seeds a global value. */
/* Copies the stat entry selected by the 4-bit index in the byte before the stat block from gStatEntries into gGameStatus, recomputes derived stats, then sets a flag and seeds RNG. */ void applyStatEntry(void)
{
  struct S25368 *gameStatus = &gGameStatus;
  u8 *statusHeader = (u8 *)gameStatus - 0x10;
  s32 entryIndex = statusHeader[0xC] & 0xF;
  struct Entry *entry = (struct Entry *)(gStatEntries + entryIndex * 7 * 4);

  gameStatus->f94 = entry->b0;
  gameStatus->f95 = entry->b1;
  gameStatus->f3C7 = entry->bC;
  gameStatus->f3C8 = entry->bD;
  gameStatus->f3C9 = entry->bE;
  gameStatus->f3CA = entry->bF;
  gameStatus->f3CB = entry->b10;
  gameStatus->f3CC = entry->b11;
  gameStatus->f3CD = entry->b12;
  gameStatus->f3CE = entry->b13;
  gameStatus->f304 = entry->b14;
  gameStatus->f305 = entry->b15;
  gameStatus->f2FC = entry->h16;
  gameStatus->f2D8 = entry->b18;

  recalcStats((u8 *)gameStatus + 0x2C4);
  gMainWorkspace.bA = 1;
  seedRng(0x36F);
  gMainWorkspace.w10 = 0;
}
