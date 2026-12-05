extern s64 sub_080C3990(s64);
extern u32 D_02021E50;
typedef struct 
{
  u32 f0;
  u32 f1;
  u32 f2;
  u32 f3;
  u32 f4;
} Num;
void *sub_080C1984(u8 *arg0, u8 *arg1, f32 unused_parameter, u8 *arg2)
{
  u32 *a = (u32 *) arg0;
  u32 *b = (u32 *) arg1;
  u32 *out = (u32 *) arg2;
  u32 ta;
  u32 tb;
  s32 f0;
  unsigned int f1;
  s32 f2;
  s32 f3;
  s32 f4;
  s32 f5;
  
  s32 f7;
  s32 sa;
  s32 __repair_phase_sa;
  s32 sb;
  s32 ea;
  s32 eb;
  u32 la;
  u32 ha;
  u32 lb;
  u32 hb;
  s32 diff;
  s32 cnt;
  s32 __repair_phase_cnt;
  u32 lo;
  u32 hi;
  s64 v;
  f0 = 0;
  ta = a[0];
  if (ta <= 1U)
  {
    f0 = 1;
  }
  if (f0 != 0)
  {
    return a;
  }
  f1 = 0;
  if ((tb = b[0]) <= 1U)
  {
    f1 = 1;
  }
  if (f1 != 0)
  {
    return b;
  }
  f2 = 0;
  if (ta == 4)
  {
    f2 = 1;
  }
  if (f2 != 0)
  {
    f3 = 0;
    if (tb == 4)
    {
      f3 = 1;
    }
    if (f3 == 0)
    {
      return a;
    }
    if (((s32) a[1]) == ((s32) b[1]))
    {
      return a;
    }
    return (void *) (&D_02021E50);
  }
  f4 = 0;
  if (tb == 4)
  {
    f4 = 1;
  }
  if (f4 != 0)
  {
    return b;
  }
  f5 = 0;
  if (tb == 2)
  {
    f5 = 1;
  }
  if (f5 != 0)
  {
    f4 = 0;
    if (ta == 2)
    {
      f4 = 1;
    }
    if (f4 == 0)
    {
      return a;
    }
    *((Num *) out) = *((Num *) a);
    out[1] = (u32) (((s32) a[1]) & ((s32) b[1]));
    return out;
  }
  f7 = 0;
  if (ta == 2)
  {
    f7 = 1;
  }
  if (f7 != 0)
  {
    return b;
  }
  ea = (s32) a[2];
  eb = (s32) b[2];
  la = a[3];
  ha = a[4];
  diff = ea - eb;
  lb = b[3];
  hb = b[4];
  if (diff < 0)
  {
    diff = -diff;
  }
  if (diff > 0x3F)
  {
    sa = (s32) a[1];
    out[0] = ta;
    out[1] = (u32) sa;
    out[2] = (u32) ea;
    if (sa == ((s32) b[1]))
    {
      out[3] = 0;
      out[4] = 0;
    }
    else
    {
      out[3] = 0xFFFFFFFF;
      out[4] = 0xFFFFFFFF;
    }
    return out;
  }
  sb = (s32) b[1];
  __repair_phase_sa = (s32) a[1];
  if (ea > eb)
  {
    cnt = ea - eb;
    do
    {
      lb &= 1; lb = (lb | ((hb & 1) << 31)) | (lb >> 1);
      hb >>= 1;
      cnt -= 1;
    }
    while (cnt != 0);
    cnt = ea;
  }
  else
  {
    s32 __repair_phase_cnt;
    cnt = ea;
    if (eb > ea)
    {
      __repair_phase_cnt = eb - ea;
      do
      {
        la = ((ha & 1) << 31) | ((la & 1) | (la >> 1));
        ha >>= 1;
        __repair_phase_cnt -= 1;
      }
      while (__repair_phase_cnt != 0);
      cnt = eb;
    }
  }
  if (__repair_phase_sa != sb)
  {
    u32 lo;
    if (__repair_phase_sa != 0)
    {
      v = sub_080C3990((((s64) ha) << 32) | la);
      lo = ((u32) v) + lb;
      hi = (((u32) (v >> 32)) + hb) + ((lo < ((u32) v)) ? (1) : (0));
    }
    else
    {
      lo = la - lb;
      hi = (ha - hb) - ((la < lb) ? (1) : (0));
    }
    if (((s32) hi) >= 0)
    {
      out[1] = (unsigned long long) 0;
      out[2] = (u32) cnt;
      out[3] = lo;
      out[4] = hi;
    }
    else
    {
      out[1] = 1;
      out[2] = (u32) cnt;
      v = sub_080C3990((((s64) hi) << 32) | lo);
      out[4] = (u32) (v >> 32);
      out[3] = (u32) v;
    }
  }
  else
  {
    u32 lo;
    lo = la + lb;
    out[0] = 3;
    out[1] = (u32) __repair_phase_sa;
    out[3] = lo;
    out[2] = (u32) cnt;
    hi = (ha + hb) + ((lo < la) ? (1) : (0));
    out[4] = hi;
    if ((hi > 0x1FFFFFFF) || ((hi == 0x1FFFFFFF) && (lo > ((u32) (-2)))))
    {
      lo = ((hi <<= 31) | (lb & 1)) | (lo >> 1);
      out[3] = lo;
      hi = hi >> 1;
      out[4] = hi;
      out[2] = (u32) (cnt + 1);
    }
  }
  return out;
}

