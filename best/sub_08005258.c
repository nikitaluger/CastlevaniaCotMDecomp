typedef s32 (*Fn)(s32);
extern Fn D_08671BFC[];
inline static int inline_fn(s32 arg0, u32 arg1)
{
  return (arg0 >> 0x10) - (arg1 >> 0x10);
}

inline static s32 inline_fn2(s32 arg0)
{
  return arg0 >> 8;
}

void sub_08005258(void)
{
  s32 v0;
  s32 v1;
  s32 v2;
  s32 v3;
  s32 v4;
  s32 p0;
  s32 p1;
  s32 p2;
  s32 x1;
  s32 a0;
  s32 a1;
  s32 a2;
  s32 b1;
  s32 b2;
  s32 b3;
  s32 b4;
  s32 nb0;
  s32 bp0;
  s32 bx;
  s32 bp1;
  s32 by;
  s32 bp2;
  s32 c0;
  s32 c1;
  s32 c2;
  s32 c3;
  s32 c4;
  s32 nc0;
  s32 cp0;
  s32 cx;
  s32 cp1;
  s32 cy;
  s32 cp2;
  s32 d0;
  s32 d1;
  s32 d2;
  s32 e0;
  s32 e1;
  s32 e2;
  s32 e3;
  s32 e4;
  s32 ep0;
  s32 ex;
  s32 ep1;
  s32 ey;
  s32 ep2;
  s32 f0;
    s32 __repair_f0_1;
  s32 f1;
  s32 f2;
  s32 g0;
  s32 h0;
  s32 h1;
  s32 h2;
  Fn *pf;
  s32 temp;
  s32 temp2;
  s32 __repair_phase_temp2;
  s32 temp3;
  s32 temp4;
  s32 temp5;
  s32 temp6;
  s32 temp7;
  s32 temp8;
  s32 temp9;
  pf = &D_08671BFC[0];
  v0 = (*pf)((*((u16 *) 0x0300269C)) + 0x4000);
  f0 = (*pf)((*((u16 *) 0x030026A8)) + 0x4000);
  v2 = (*pf)(*((u16 *) 0x03002914));
  v3 = (*pf)(*((u16 *) 0x0300269C));
  v4 = (*pf)(*((u16 *) 0x030026A8));
  temp4 = v0 / 0x100;
  __repair_phase_temp2 = temp4; temp = __repair_phase_temp2 * f0;
  p0 = temp;
  if (p0 < 0)
  {
    {
      p0 += 0xFFFF;
    }
  }
  v1 = v2;
  if (v1 < 0)
  {
    do
    {
      v1 += 0xFF;
    }
    while (0);
  }
  p1 = v3 * inline_fn2(v1);
  if (p1 < 0)
  {
    do
    {
      p1 += 0xFF;
    }
    while (0);
  }
  v4 = v4;
  if (v4 < 0)
  {
    do
    {
      v4 += 0xFF;
    }
    while (0);
  }
  temp2 = inline_fn2(p1);
  p2 = (temp5 = inline_fn2(v4)) * temp2;
  if (p2 < 0)
  {
    do
    {
      p2 += 0xFFFF;
    }
    while (0);
  }
  f0 = (p0 >>= 0x10);
  a0 = (p2 >> 0x10); temp8 = f0 - a0;
  *((s32 *) 0x02025B90) = temp8;
  a0 = (*pf)((*((u16 *) 0x03002914)) + 0x4000);
  a1 = (*pf)(*((u16 *) 0x030026A8));
  if (a0 < 0)
  {
    do
    {
      a0 += 0xFF;
    }
    while (0);
  }
  a2 = inline_fn2(a0) * a1;
  if (a2 < 0)
  {
    do
    {
      a2 += 0xFFFF;
    }
    while (0);
  }
  b1 = a2 >> 0x10;
  *((s32 *) 0x02025FD8) = b1;
  temp3 = (*pf)(*((u16 *) 0x0300269C));
  b1 = (*pf)((*((u16 *) 0x030026A8)) + 0x4000);
  b2 = (*pf)(*((u16 *) 0x03002914));
  b3 = (*pf)((*((u16 *) 0x0300269C)) + 0x4000);
  b4 = (*pf)(*((u16 *) 0x030026A8));
  nb0 = -temp3;
  if (nb0 < 0)
  {
    do
    {
      nb0 += 0xFF;
    }
    while (0);
  }
  bp0 = inline_fn2(nb0) * b1;
  if (bp0 < 0)
  {
    do
    {
      bp0 += 0xFFFF;
    }
    while (0);
  }
  bx = b2;
  if (bx < 0)
  {
    do
    {
      bx += 0xFF;
    }
    while (0);
  }
  bp1 = b3 * inline_fn2(bx);
  do
  {
    if (bp1 < 0)
    {
      do
      {
        bp1 += 0xFF;
      }
      while (0);
    }
  }
  while (0);
  by = b4;
  if (by < 0)
  {
    do
    {
      by += 0xFF;
    }
    while (0);
  }
  bp2 = inline_fn2(by) * inline_fn2(bp1);
  if (bp2 < 0)
  {
    do
    {
      bp2 += 0xFFFF;
    }
    while (0);
  }
  do { *((s32 *) 0x02025FE0) = inline_fn(bp0, bp2);
  c0 = (*pf)((*((u16 *) 0x0300269C)) + 0x4000);
  c1 = (*pf)(*((u16 *) 0x030026A8));
  c2 = (*pf)(*((u16 *) 0x03002914));
  c3 = (*pf)(*((u16 *) 0x0300269C));
  c4 = (*pf)((*((u16 *) 0x030026A8)) + 0x4000);
  nc0 = -c0;
  if (nc0 < 0)
  {
    do
    {
      nc0 += 0xFF;
    }
    while (0);
  }
  cp0 = inline_fn2(nc0) * c1;
  if (cp0 < 0)
  {
    do
    {
      cp0 += 0xFFFF;
    }
    while (0);
  } } while (0);
  cx = c2;
  if (cx < 0)
  {
    do
    {
      cx += 0xFF;
    }
    while (0);
  }
  cp1 = c3 * inline_fn2(cx);
  if (cp1 < 0)
  {
    do
    {
      cp1 += 0xFF;
    }
    while (0);
  }
  cy = c4;
  if (cy < 0)
  {
    do
    {
      cy += 0xFF;
    }
    while (0);
  }
  temp2 = inline_fn2(cp1); cp2 = inline_fn2(cy) * temp2;
  if (cp2 < 0)
  {
    do
    {
      cp2 += 0xFFFF;
    }
    while (0);
  }
  *((s32 *) 0x02025B94) = inline_fn(cp0, cp2);
  d0 = (*pf)((*((u16 *) 0x03002914)) + 0x4000);
  d1 = (*pf)((*((u16 *) 0x030026A8)) + 0x4000);
  if (d0 < 0)
  {
    do
    {
      d0 += 0xFF;
    }
    while (0);
  }
  d2 = inline_fn2(d0) * d1;
  if (d2 < 0)
  {
    do
    {
      d2 += 0xFFFF;
    }
    while (0);
  }
  do { temp6 = d2 >> 0x10;
  *((s32 *) 0x02025B98) = temp6;
  e0 = (*pf)(*((u16 *) 0x0300269C));
  e1 = (*pf)(*((u16 *) 0x030026A8));
  e2 = (*pf)(*((u16 *) 0x03002914));
  e3 = (*pf)((*((u16 *) 0x0300269C)) + 0x4000);
  e4 = (*pf)((*((u16 *) 0x030026A8)) + 0x4000);
  if (e0 < 0)
  {
    do
    {
      e0 += 0xFF;
    }
    while (0);
  }
  ep0 = inline_fn2(e0) * e1;
  if (ep0 < 0)
  {
    do
    {
      ep0 += 0xFFFF;
    }
    while (0);
  } } while (0);
  ex = e2;
  if (ex < 0)
  {
    do
    {
      ex += 0xFF;
    }
    while (0);
  }
  ep1 = inline_fn2(ex) * e3;
  if (ep1 < 0)
  {
    do
    {
      do
      {
        do
        {
          ep1 += 0xFF;
        }
        while (0);
      }
      while (0);
    }
    while (0);
  }
  ey = e4;
  if (ey < 0)
  {
    do
    {
      ey += 0xFF;
    }
    while (0);
  }
  ep2 = inline_fn2(ey) * inline_fn2(ep1);
  if (ep2 < 0)
  {
    do
    {
      ep2 += 0xFFFF;
    }
    while (0);
  }
  *((s32 *) 0x02025FD0) = inline_fn(ep0, ep2);
  __repair_f0_1 = (*pf)((*((u16 *) 0x03002914)) + 0x4000);
  f1 = (*pf)(*((u16 *) 0x0300269C));
  if (__repair_f0_1 < 0)
  {
    do
    {
      __repair_f0_1 += 0xFF;
    }
    while (0);
  }
  f2 = inline_fn2(__repair_f0_1) * f1;
  if (f2 < 0)
  {
    do
    {
      f2 += 0xFFFF;
    }
    while (0);
  }
  temp7 = f2 >> 0x10;
  *((s32 *) 0x02025FE8) = temp7;
  g0 = (*pf)(*((u16 *) 0x03002914));
  if (g0 < 0)
  {
    do
    {
      g0 += 0xFF;
    }
    while (0);
  }
  *((s32 *) 0x02025BC0) = inline_fn2(g0);
  h0 = (*pf)((*((u16 *) 0x03002914)) + 0x4000);
  h1 = (*pf)((*((u16 *) 0x0300269C)) + 0x4000);
  if (h0 < 0)
  {
    do
    {
      h0 += 0xFF;
    }
    while (0);
  }
  h2 = inline_fn2(h0) * h1;
  if (h2 < 0)
  {
    do
    {
      do { h2 += 0xFFFF; } while (0);
    }
    while (0);
  }
  do { do { temp9 = h2 >> 0x10; } while (0); } while (0);
  *((s32 *) 0x02025FD4) = temp9;
}

