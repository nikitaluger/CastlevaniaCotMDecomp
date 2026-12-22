extern s32 scaleByRandom(s32);
extern void spawnParameterizedEffect(s32, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Spawn a scatter object: derive two coordinates from a random roll and the
 * given kind, add the per-slot offsets from the two tables in gCameraState
 * indexed by (gMainWorkspace[0x18A8] + 1) << 6, then pass them to spawnParameterizedEffect. */
/**
 * Spawn a scatter effect at a random point on the screen edge: pick a perimeter position from a random
 * roll, convert it to a 16.16 world position by adding the active record's view origin from
 * gCameraState, and forward the position and effect kind to spawnParameterizedEffect.
 */
void spawnEdgeScatterEffect(s32 variant)
{
  s32 kind;
  char fracShift;
  s32 rand; s32 t; s32 x; s32 y; s32 sum;
  u8 *camState; u8 *workspace; s32 recordIndex; s32 recordOffset; int halfUnit; s32 tableOfs;
  s32 *xSlotPtr; s32 xSlot; s32 *ySlotPtr; s32 ySlot;
  fracShift = 8;
  kind = variant;
  halfUnit = 0x80 << fracShift;
  rand = scaleByRandom(0xC8 << 1);
  t = rand;
  if (t <= 0xEF)
  {
    t = t << 16;
    rand = kind * 7;
    rand = rand << 18;
    x = t - rand;
    y = (s32) 0xFFE40000;
  }
  else
  {
    t = t - 0xF0;
    rand = -1;
    x = (s32) 0xFFE40000;
    if (kind == rand) { x = 0x86 << 17; }
    if (kind || tableOfs)
    {
      rand = t << 16;
      t = (s32) 0xFFE40000;
      y = rand + t;
    }
    else
    {
      rand = t << 16;
      t = (s32) 0xFFE40000;
      y = rand + t;
    }
  }
  rand = halfUnit;
  sum = x + rand;
  camState = gCameraState;
  workspace = gMainWorkspace;
  recordIndex = workspace[0x18A8];
  recordIndex = recordIndex + 1;
  recordOffset = recordIndex << 6;
  tableOfs = 0x1278;
  xSlotPtr = (s32 *) ((camState + tableOfs) + recordOffset);
  xSlot = *xSlotPtr;
  x = sum + xSlot;
  sum = y + ((s32) 0xFFFF8000);
  rand = 0x127C;
  ySlotPtr = (s32 *) ((camState + rand) + recordOffset);
  ySlot = *ySlotPtr;
  y = sum + ySlot;
  t = y;
  spawnParameterizedEffect(x, y, kind);
}
