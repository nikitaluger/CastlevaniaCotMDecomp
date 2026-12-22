extern void moveEntityWithCollision(void *, s32);
extern void advanceMotion(void *, s32);
extern void spawnEffectAt(s32, s32, s32);
extern s32 randomSignedOffset(s32);
extern void invokeScriptStep(void *, void *, u32);
extern u32 gScriptCallbackTable[];
extern s32 D_08101AC4[];
extern s32 D_08101ACC[];

void sub_080A2A28(u8 *actor)
{
  u8 *sprite = *((u8 **) (actor + 0x38));
  u8 *work = *((u8 **) (actor + 0x3C));
  if ((*((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19))) & 2)
  {
    u32 masked = 0xFFF & (*((u16 *) sprite));
    u32 bits = 0xFFFFC000;
    if (actor)
    {
      actor = sprite;
      masked |= bits;
    }
    else
    {
      actor = sprite;
      masked |= bits;
    }
 do { *((u16 *) actor) = masked; } while (0);
  }
  if ((*((s32 *) (work + 0xC))) > 0x500000)
  {
    moveEntityWithCollision(work, D_08101AC4[*((u8 *) (actor + 0x50))]);
  }
  else
  {
    advanceMotion(work, D_08101AC4[*((u8 *) (actor + 0x50))]);
  }
  if (((*((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19))) & 7) == ((*((u8 *) (actor + 0x4C))) & 7))
  {
    spawnEffectAt(*((s32 *) (work + 8)), *((s32 *) (work + 0xC)), 8);
  }
  if ((*((u16 *) (work + 2))) != 0)
  {
    *((u32 *) (work + 0x14)) = D_08101ACC[*((u8 *) (actor + 0x50))];
    *((u32 *) (work + 0x10)) = randomSignedOffset(0x10000);
    *((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19)) = 0;
    {
      u32 *cmdTable = gScriptCallbackTable;
      invokeScriptStep(actor + 0x18, actor + 0x22, *cmdTable);
    }
  }
}
