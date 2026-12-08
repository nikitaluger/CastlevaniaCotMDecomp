extern s32 getAngleFromDelta(s32 arg0, s32 arg1);
extern s32 sub_080C31E0(s32 angle, u32 table);
extern u32 gTrigFuncTable;
volatile unsigned int fixedPointDistance(s32 arg0, s32 arg1)
{
  s32 x;
  s32 y;
  u32 b;
  u32 shift;
  s32 a;
  s32 angle;
  u32 *tp;
  x = arg0;
  if (x < 0)
  {
    x = -x;
  }
  y = arg1;
  if (y < 0)
  {
    y = -y;
  }
  shift = 0x10;
  if (((u32) x) < ((u32) y))
  {
    if (x & 0xFF800000)
    {
      do
      {
        shift--;
        x = ((u32) x) >> 1;
        y = ((u32) y) >> 1;
      }
      while (x & 0xFF800000);
    }
  }
  else
  {
    while (y & 0xFF800000)
    {
      shift--;
      x = ((u32) x) >> 1;
      y = ((u32) y) >> 1;
    }

  }
  angle = getAngleFromDelta(y, x);
  tp = &gTrigFuncTable;
  a = sub_080C31E0(angle + 0x4000, *tp);
  b = sub_080C31E0(angle, *tp);
  while (1)
  {
    if (shift == 0)
    {
      goto simple_ret;
    }
    if ((0xFFFF0000 & x) != 0)
    {
      goto down;
    }
    if ((y & 0xFFFF0000) == 0)
    {
      goto final_check;
    }
    down:
    x = ((u32) x) >> 1;

    y = ((u32) y) >> 1;
    shift--;
  }

  final_check:
  if (shift != 0)
  {
    u32 r1;
    r1 = (double) ((((u32) (a * x)) >> 1) + (((u32) (b * y)) >> 1));
    return ((((u32) (b * y)) >> 1) + (((u32) (a * x)) >> 1)) >> (shift - 1);
  }

  simple_ret:
  return ((u32) ((a * x) + (b * y))) >> shift;

}

