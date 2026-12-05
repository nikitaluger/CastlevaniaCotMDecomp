s32 scaleByRandom(s32);
s32 randomSignedOffset(s32);
void spawnType211Effect(s32, s32, s32, s32, s32, s32);
s16 divInt32(s16, s32);
s16 signedRemainder(s16, s32);
void startScriptStep(void *, void *, void *);
extern u8 gScriptedEffectAnimFrames[];
extern void *gScriptCmdCallbackTable;

/* Periodic entity update: occasionally spawns an effect/projectile, counts down
 * a timer, and on expiry resets it and advances to the next script step. */
/* Periodic entity update: occasionally spawns an effect/projectile, counts down a timer, and on expiry resets it and advances to the next script step. */ void updatePeriodicEffect(void *self)
{
  u8 *gfx = *(u8 **)(self + 0x38);
  u8 *body = *(u8 **)(self + 0x3C);
  u8 *state = body + 0x48;
  u8 *pTable = gScriptedEffectAnimFrames;
  s32 animIdx = *(s32 *)state;
  s32 tableOffset = animIdx * 4;
  pTable += 2;
  *(u16 *)(gfx + 0x28) = *(u16 *)(pTable + tableOffset);
  if (signedRemainder(*(s16 *)(state + 0x14), 6) == 0)
  {
    s32 spawnX = (*(s32 *)(body + 8)) + randomSignedOffset(0xE0000);
    s32 spawnY = (*(s32 *)(body + 0xC)) + 0x30000;
    s32 speed = scaleByRandom(0x8000) + 0x2000;
    s16 phase = divInt32(*(s16 *)(state + 0x14), 6);
    phase = signedRemainder(phase, 3);
    spawnType211Effect(spawnX, spawnY, 0, speed, 0x16C1, phase);
  }
  (*(s16 *)(state + 0x14))--;
  if ((*(s16 *)(state + 0x14)) < 0)
  {
    *(s16 *)(state + 0x14) = 3;
    *((u8 *)self + ((*(s16 *)(self + 0x22)) * 2) + 0x19) = 0;
    {
      void **pBB0 = &gScriptCmdCallbackTable;
      startScriptStep(self + 0x18, self + 0x22, *pBB0);
    }
  }
}
