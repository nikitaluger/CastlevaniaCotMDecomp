extern s32 effectGfxAvailable(s32);
extern void *spawnBudgetedEffect(void *, s32);
extern unsigned int scaleByRandom(u32);
struct D25FF0_443EC
{
  u8 _p[0x18A8];
  u8 idx;
};
struct D21E90_443EC
{
  u8 _p[0x1278];
  u32 vals[1];
};
extern struct D25FF0_443EC gMainWorkspace;
extern struct D21E90_443EC gCameraState;
void sub_080443EC(void *arg0)
{
  s32 r4;
  void *r5;
  u8 *p;
  s32 v;
  s32 new_var2;
  u8 *new_var;
  u32 off;
  u8 *q;
  u32 tmp;
  
s32 __repair_phase_lo;
  s32 hi;
  s32 a;
  s32 base;
  s32 upper;
  r4 = 0;
  if (effectGfxAvailable(0x33) != 0)
  {
    return;
  }
  new_var = ((u8 *) arg0) + 0x30;
  r5 = *((void **) new_var);
  while (r5 != 0)
  {
    r4++;
    r5 = *((void **) (((u8 *) r5) + 0x2C));
  }

  if (r4 > 7)
  {
    return;
  }
  p = ((u8 *) arg0) + 0x7C;
  v = ((s32) (*p)) - 1;
  *p = (u8) v;
  if (((s8) v) != 0)
  {
    return;
  }
  *p = 0x2D;
  r5 = spawnBudgetedEffect(arg0, 0x8D << 1);
  if (r5 == 0)
  {
    return;
  }
  {
    s32 b;
    u8 *p1;
    do { p1 = (u8 *) (&gCameraState);
    v = gMainWorkspace.idx;
    v = (v + 1); off = v << 6;
    q = p1 + 0x1278;
    tmp = *((u32 *) (off + q));
    __repair_phase_lo = ((s32) tmp) + 0x8000; } while (0);
    hi = ((s32) tmp) + 0xF08000;
    upper = b;
    do { do { do { a = (base = *((s32 *) (((u8 *) arg0) + 0x5C))); } while (0); } while (0); } while (0);
    upper = (b = *((s32 *) (((u8 *) arg0) + 0x6C)));
    new_var2 = a;
    if ((__repair_phase_lo < new_var2) && (hi > b))
    {
      goto compute;
    }
    if ((hi < new_var2) || (__repair_phase_lo > b))
    {
      goto compute;
    }
    if (__repair_phase_lo < new_var2)
    {
      do { base = a; } while (0);
      upper = (new_var2 = hi);
    }
    else
      if ((((s32) tmp) + 0xF08000) > b)
    {
      base = __repair_phase_lo;__repair_phase_lo=0;
    }
    else
    {
      base = __repair_phase_lo;
      do { upper = new_var2; } while (0);
    }
    compute:
    *((u32 *) (((u8 *) r5) + 0x4C)) = (u32) (scaleByRandom((u32) (upper - base)) + base);

    *((u32 *) (0x5C + ((u8 *) r5))) = *((u32 *) (((u8 *) arg0) + 0x3C));
    *((u32 *) (((u8 *) r5) + 0x6C)) = *((u32 *) (((u8 *) arg0) + 0x4C));
  }
}

