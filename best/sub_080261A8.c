extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 sub_08014A6C(void *, s32, s32, s32);
extern void sub_080269D4(void *, s32);
extern void setSlotObjectFlags(void *, s32);
extern s32 isObjectInView(s32, s32, u16, s32, u16, u16);
extern s32 sub_08026A04(void *);
extern s32 getSpriteFacingSign(void *);
extern s32 signOf(s32);
extern s32 isPointWithinRange(void *, s32, s32, s32, s32);
extern void setRandomMotionOffsets(void *, void *);
extern void sub_08014B1C(void *, void *, s32, s32);
extern void setSpriteFlip(void *, s32);
extern void _call_via_r3(void *, void *, s32, void *);
extern void *gScriptStepCallbacks;
struct MainWorkspaceSub261A8
{
  u8 _0[0x1728];
  s32 x;
  s32 y;
};
extern struct MainWorkspaceSub261A8 gMainWorkspace;
inline static int inline_fn(s32 *arg0, s32 arg1, int arg2)
{
  return (*arg0) + (arg1 >> arg2);
}

void sub_080261A8(void *arg0)
{
int __repair_literal;

  u8 *sprite;
  u8 *work;
  u8 *state48;
  u8 *motion;
  u8 *temp;
  s16 idx;
  void **scriptTable;
  s32 val;
    s32 val_a1;
  temp = *((u8 **) (((u8 *) arg0) + 0x38));
  sprite = temp;
  work = *((u8 **) (((u8 *) arg0) + 0x3C));
  motion = work + 0x34;
  state48 = work + 0x48;
  setAnimationFrame(sprite, motion, 0, 1);
  if ((*((s16 *) (state48 + 0x10))) == 1)
  {
    if (sub_08014A6C(work, *((s32 *) (state48 + 0x38)), 0x1800, 0) == 1)
    {
      s16 z2 = 0;
      u16 dly = 0x168;
      u8 zero = 0;
      (void) z2;
      *((s16 *) (state48 + 0x10)) = 0;
      *((u16 *) (state48 + 0x1C)) = dly;
      sub_080269D4(arg0, 0x20);
      setSlotObjectFlags(arg0, 4);
      if ((*((s16 *) (state48 + 0x1E))) == 0)
      {
        void **scriptTable_a1;
        s16 idx_a1;
        idx_a1 = *((s16 *) (((u8 *) arg0) + 0x22));
        *((u8 *) ((((u8 *) arg0) + (idx_a1 * 2)) + 0x19)) = zero;
        {
          scriptTable_a1 = &gScriptStepCallbacks;
          _call_via_r3(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, 2, *scriptTable_a1);
        }
      }
      else
      {
        idx = *((s16 *) (((u8 *) arg0) + 0x22));
        *((u8 *) ((((u8 *) arg0) + (idx * 2)) + 0x19)) = zero;
        {
          scriptTable = &gScriptStepCallbacks;
          _call_via_r3(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, 3, *scriptTable);
        }
      }
    }
  }
  else
  {
    s32 timer;
    s32 z;
    timer = *((u16 *) (state48 + 0x1C));
    timer--;
    z = 0;
    __repair_literal = 0;
*((u16 *) (state48 + 0x1C)) = timer;

    if (((s16) timer) < __repair_literal)
    {
      if (isObjectInView(*((s32 *) (work + 8)), *((s32 *) (work + 0xC)), 0, 0, 0, 0) == 1)
      {
        if (sub_08026A04(arg0) == 1)
        {
          s32 facing = getSpriteFacingSign(sprite);
          s32 signVal = signOf(*((s32 *) (work + 8)));
          if (facing == signVal)
          {
            *((u16 *) (state48 + 0x10)) = 1;
          }
        }
      }
      *((u16 *) (state48 + 0x1C)) = 0x5A;
    }
    {
      s32 targetX;
      s32 targetY;
      targetX = gMainWorkspace.x + (*((s32 *) (state48 + 8)));
      (void)&val;
      val = gMainWorkspace.y + (*((s32 *) (state48 + 0xC)));
      if (isPointWithinRange(work, targetX, val, 0x100000, 0x100000) == 1)
      {
        setRandomMotionOffsets(state48 + 8, state48 + 0xC);
      }
      sub_08014B1C(work, state48 + 0x34, targetX, val);
      {
        s32 result;
        (void)&targetY;
        targetY = ((*((u32 *) (state48 + 0x38))) + 0x4000) & 0xFFFF;
        if (targetY <= 0x7FFF)
        {
          if (((s32) targetY) <= 0x3FFF)
          {
            s32 result_2;
            result_2 = inline_fn((s32 *) (state48 + 0x18), (s32) targetY, 5);
            *((u32 *) (state48 + 0x18)) = result_2 & 0xFFFF;
          }
          else
          {
s32 __block_val;

            s32 result_1;
            __block_val = 0x8000 - ((s32) targetY);
            if (__block_val < 0)
            {
              __block_val += 31;
            }
            val = (__block_val >> 5); result_1 = (*((s32 *) (state48 + 0x18))) + val;
            *((u32 *) (state48 + 0x18)) = result_1 & 0xFFFF;
          }
        }
        else
          if (((s32) targetY) <= 0xBFFF)
        {
          s32 result_4;
          val_a1 = ((s32) targetY) - 0x8000;
          if (val_a1 < 0)
          {
            val_a1 += 31;
          }
          result_4 = inline_fn((s32 *) (state48 + 0x18), val_a1, 5);
          *((u32 *) (state48 + 0x18)) = result_4 & 0xFFFF;
        }
        else
        {
          s32 result_3;
          val_a1 = 0x10000 - ((s32) targetY);
          if (val_a1 < 0)
          {
            val_a1 += 31;
          }
          result_3 = (*((s32 *) (state48 + 0x18))) - (val_a1 >> 5);
          *((u32 *) (state48 + 0x18)) = result_3 & 0xFFFF;
        }
      }
      setSpriteFlip(sprite, *((s32 *) (state48 + 0x38)));
    }
    (void) z;
  }
}

