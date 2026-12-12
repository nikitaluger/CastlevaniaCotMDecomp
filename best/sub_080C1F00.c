extern void sub_080C18AC(u32 *src, s32 *dst);
extern u32 sub_080C1764(u32 *v);
inline static u64 inline_fn(s32 *arg0, int arg1)
{
  return (u64) ((u32) arg0[arg1]);
}

u32 sub_080C1F00(u32 a, u32 b, f32 unused_parameter, u32 c, u32 d)
{
  int record_index;
  int unused_choice;
  s32 v[5];
  s32 w[5];
  s32 *vp;
  u32 *res;
  s8 t;
  u64 acc;
  u64 m;
  u64 wm;
  u64 bit;
  sub_080C18AC(&a, v);
  sub_080C18AC(&c, w);
  vp = v;
  t = (((u32) vp[0]) <= 1) ? (1) : (0);
  if (t)
  {
    res = (u32 *) vp;
    goto done;
  }
  t = (((u32) w[0]) <= 1) ? (1) : (0);
  if (t)
  {
    res = (u32 *) w;
    goto done;
  }
  vp[1] ^= w[1];
  t = (vp[0] == 4) ? (1) : (0);
  if (!t)
  {
    t = (vp[0] == 2) ? (1) : (0);
    if (!t)
    {
      goto leq;
    }
  }
  if (vp[0] == w[0])
  {
    res = (u32 *) 0x02021E50;
  }
  else
  {
    res = (u32 *) vp;
  }
  goto done;
  leq:
  t = (w[0] == 4) ? (1) : (0);

  if (t)
  {
    vp[4] = 0;
    vp[3] = 0;
    res = (u32 *) vp;
    goto done;
  }
  t = (w[0] == 2) ? (1) : (0);
  if (t)
  {
    vp[0] = 4;
    goto lval;
  }
  record_index = 2;
  unused_choice = (a) ? (1) : (2);
  vp[record_index] = vp[record_index] - w[record_index];
  unused_choice = ((u64) ((u32) vp[4])) << 32; m = unused_choice | ((u64) ((u32) vp[3]));
  unused_choice = ((u64) ((u32) w[4])) << 32; wm = unused_choice | inline_fn(w, 3);
  if (wm > m)
  {
    do
    {
      m <<= 1;
      vp[record_index] = vp[record_index] - 1;
    }
    while (0);
  }
  acc = 0;
  bit = 1ULL << 60;
  do
  {
    do
    {
      if (m >= wm)
      {
        acc |= bit;
        m -= wm;
      }
      bit >>= 1;
      m <<= 1;
    }
    while (bit != 0);
  }
  while (0);
  if ((acc & 0xFF) == 0x80)
  {
    if (((acc & 0x100) != 0) || (m != 0))
    {
      acc += 0x80;
    }
  }
  vp[3] = (s32) ((u32) acc);
  vp[4] = (s32) ((u32) (acc >> 32));
  lval:
  res = (u32 *) vp;

  done:
  return sub_080C1764(res);

}

