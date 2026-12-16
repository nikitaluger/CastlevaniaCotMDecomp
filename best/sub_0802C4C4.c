extern u8 gMainWorkspace[];
extern void *spawnBudgetedEffect(u32 arg0, s32 effect);
extern s32 getSpriteFacingSign(void *sprite);
extern s32 signOf(s32 value);
extern s32 absXFromFocus(s32 x);
extern s32 absYFromFocus(s32 y);
extern s32 sub_08014964(s32);
extern s32 divInt32(s32 num, s32 den);
extern s32 scaleByRandom(u32 arg);
extern void sub_080C31E8(void *, void *, s32);
extern u8 gScriptCmdCallbackTable[];
void sub_0802C4C4(u8 *self)
{
  u8 *sprite;
  u8 *actor;
  u8 *base;
  void *effect;
  s32 facing;
  s32 sign;
  s32 y;
  s32 __repair_phase_y;
  s32 r8;
  s32 r8_b1;
  s32 absy;
  s32 r2;
  s32 t;
  s32 ay;
  s32 __repair_phase_ay;
  s16 val;
  u8 *step;
  u8 *kind;
  sprite = *((u8 **) (self + 0x38));
  actor = *((u8 **) (self + 0x3C));
  kind = actor + 0x34;
  if (kind[1] != 2)
  {
    return;
  }
  if ((*((u32 *) (kind + 4))) != ((u32) ((*((u16 *) (kind + 2))) - 1)))
  {
    return;
  }
  base = gMainWorkspace;
  effect = spawnBudgetedEffect(*((u32 *) (base + 0x1870)), 0xC8);
  do
  {
    if (effect != 0)
    {
      facing = getSpriteFacingSign(sprite);
      sign = signOf(*((s32 *) (actor + 8)));
      {
        s32 raw;
        raw = absXFromFocus(*((s32 *) (actor + 8)));
        __repair_phase_y = (raw < 0) ? ((raw + 0xFFFF) >> 16) : (raw >> 16);
        raw = absYFromFocus(*((s32 *) (actor + 0xC)));
        y = (raw < 0) ? ((raw + 0xFFFF) >> 16) : (raw >> 16);
      }
      if (__repair_phase_y > 0xA0)
      {
        __repair_phase_y = 0xA0;
      }
      if (y > 0x78)
      {
        y = 0x78;
      }
      if (sign == facing)
      {
        r8 = divInt32(__repair_phase_y << 16, 0x88);
      }
      else
      {
        r8_b1 = scaleByRandom(0x1001);
        absy = sub_08014964(*((s32 *) (actor + 0xC)));
        if (absy < 0)
        {
          r2 = (divInt32(((__repair_phase_y + y) * 3) << 15, 0xF80000) << 16) + 0x20000;
        }
        else
        {
          r2 = 0x20000;
        }
        if (facing > 0)
        {
          y = *((s32 *) (actor + 8));
          if (y < 0)
          {
            y += 0xFFFF;
          }
          y >>= 16;
          y += 0x0E;
          do
          {
            *((s16 *) (((u8 *) effect) + 0x4C)) = (s16) y;
            *((s32 *) (((u8 *) effect) + 0x5C)) = r8_b1;
            ay = *((s32 *) (actor + 0x0C));
            if (ay < 0)
            {
              ay += 0xFFFF;
            }
            ay >>= 16;
            ay -= 0x18;
            *((s16 *) (((u8 *) effect) + 0x54)) = (s16) ay;
            *((s32 *) (((u8 *) effect) + 0x6C)) = -r2;
            val = *((s16 *) (actor + 0x1C));
            *((s16 *) (((u8 *) effect) + 0x7C)) = val;
          }
          while (0);
        }
        else
        {
          ;
          if ((*((s32 *) (actor + 8))) < 0)
          {
            __repair_phase_y += 0xFFFF;
          }
          __repair_phase_y >>= 16;
          __repair_phase_y -= 0x0E;
          *((s16 *) (((u8 *) effect) + 0x4C)) = (s16) __repair_phase_y;
          y = 0x5C;
          *((s32 *) (((u8 *) effect) + y)) = -r8_b1;
          __repair_phase_ay = *((s32 *) (actor + 0x0C));
          if (__repair_phase_ay < 0)
          {
            __repair_phase_ay += 0xFFFF;
          }
          __repair_phase_ay >>= 16;
          __repair_phase_ay -= 0x18;
          *((s16 *) (((u8 *) effect) + 0x54)) = (s16) __repair_phase_ay;
          *((s32 *) (((u8 *) effect) + 0x6C)) = -r2;
          val = *((s16 *) (actor + 0x1C));
          *((s16 *) (((u8 *) effect) + 0x7C)) = val;
        }
      }
    }
  }
  while (0);
  step = self + (2 * (*((s16 *) (self + 0x22))));
  *((u8 *) (step + 0x19)) = 0;
  {
    s32 **slot = (s32 **) 0x08671BB0;
    do
    {
      do
      {
        sub_080C31E8(self + 0x18, self + 0x22, *slot);
      }
      while (0);
    }
    while (0);
  }
}
