extern s32 scaleByRandom(s32);
extern s32 randomSignedOffset(s32);
extern void spawnEffectAt(s32, s32, s32);
extern void spawnType207Effect(s32, s32, s32, s32, s32, u16, u16);
extern void copyBytes(void *, u8 *, s32);
extern void sub_080C31E0(void *, s32);
extern s32 signedRemainder(s32, s32);
extern s32 gEffectSpawnCounter;
extern u8 gMainWorkspace[];
extern u8 sBurstEffectOffsets[];

/** Spawns two type-207 burst effects and one type-202 effect around an actor's
 * position using randomized grid offsets from a shared pattern table, then
 * triggers a follow-up action when the actor's sub-state exceeds 0x0C. */
void spawnActorBurstEffects(u8 *actor)
{
  u8 offsetTable[0x40];
  s32 offsetBaseX;
  s32 offsetBaseY;
  s32 offsetBaseY2;
  s32 *pos;
  u8 *offsetTableY;
  s32 i;
  s32 tableIndex;
  s32 gridX;
  s32 gridY;
  s32 spawnX;
  s32 heading;
  s32 velocityY;
  s32 durationFlag;
  s32 parity;
  s32 spawnYBase;
  u8 *entry;
  u8 *srcTable;
  u8 *workspace;
  pos = *((s32 **) (actor + 0x3C));
  srcTable = (u8 *) sBurstEffectOffsets;
  copyBytes(offsetTable, srcTable, 0x40);
  i = 0;
  offsetTableY = offsetTable + 4;
  do
  {
    s32 off;
    tableIndex = (gEffectSpawnCounter * 2) + i;
    off = (tableIndex % 8) * 8;
    entry = offsetTable + off;
    gridX = *((volatile s32 *) entry);
    {
      u8 *r6p = offsetTableY + off;
      gridY = *((s32 *) r6p);
    }
    offsetBaseX = 0xFFE80000;
    spawnX = ((*pos) + randomSignedOffset(0x80000)) + ((gridX << 0x14) + offsetBaseX);
    offsetBaseY = 0xFFFC0000;
    gridY = ((*(pos + 1)) + randomSignedOffset(0x80000)) + ((gridY << 0x12) + offsetBaseY);
    {
      s32 f1 = scaleByRandom(0x2000);
      s32 f2 = signedRemainder(gEffectSpawnCounter, 5) - 2;
      heading = (f1 + 0x3000) * f2;
    }
    velocityY = 0x8000 - scaleByRandom(0x20000);
    parity = ((gEffectSpawnCounter * 2) + i) & 3;
    durationFlag = 1;
    if (parity)
    {
      durationFlag = 0;
    }
    spawnType207Effect(spawnX, gridY, heading, velocityY, 0x3000, durationFlag, 8);
    i++;
  }
  while (i <= 1);
  workspace = gMainWorkspace;
  workspace += 0x1898;
  tableIndex = *((s32 *) workspace);
  {
    s32 off = (tableIndex % 8) * 8;
    entry = offsetTable + off;
    gridX = *((volatile s32 *) entry);
    {
      u8 *r6p = offsetTableY + off;
      gridY = *((s32 *) r6p);
    }
  }
  spawnX = ((*pos) + randomSignedOffset(0x80000)) + ((gridX << 0x14) + offsetBaseX);
  offsetBaseY2 = 0x40000;
  spawnYBase = *(pos + 1) + randomSignedOffset(0x80000);
  gridY = ((gridY << 0x13) + spawnYBase) + offsetBaseY2;
  spawnEffectAt(spawnX, gridY, 8);
  if ((*((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19))) > 0x0C)
  {
    sub_080C31E0(actor, *((s32 *) (actor + 0x24)));
  }
}
