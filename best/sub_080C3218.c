extern u32 sub_080C3824(u32, u32);
extern u32 sub_080C389C(u32, u32);
s64 sub_080C3218(u32 p0, u32 p1, u32 p2, u32 p3)
{
    
    u32 __repair_x_low16;
    
  u32 flag = 0;
  u32 alo;
  
  u32 blo;
  u32 __repair_phase_bhi;
  alo = p0;
  blo = p2; __repair_phase_bhi = p3;
  if (((s32) p1) < 0)
  {
    u32 t = -alo;
    u32 h = -p1;
    flag = ~flag;
    if (t != 0)
    {
      h--;
    }
    do { alo = t; } while (0); p1 = h;
  }
  if (((s32) __repair_phase_bhi) < 0)
  {
    u32 t = -blo;
    u32 h = -__repair_phase_bhi;
    flag = ~flag;
    if (t != 0)
    {
      blo = t;
    }
    h--;
    __repair_phase_bhi = h;
  }
  {
    u32 d = blo;
    u32 sh = 0;
    u32 low16;
    u32 rem1;
    
    u32 x;
    u32 y;
    const u8 *tab = (const u8 *) 0x0865FFA4;
    if (!(d > 0xFFFF))
    {
      if (d > 0xFF)
      {
        sh = 8;
      }
    }
    else
    {
      if (d <= 0xFFFFFF)
      {
        sh = 0x10;
      }
      else
      {
        sh = 0x18;
      }
    }
    sh = 32 - (tab[d >> sh] + sh);
    if (sh != 0)
    {
      do
      {
        d = d << sh;
        p1 = (p1 << sh) | (alo >> (32 - sh));
        alo = alo << sh;
      }
      while (0);
    }
    rem1 = sub_080C389C(p1, d);
    x = sub_080C3824(p1, d);
    do { y = (rem1 << 16) | (alo >> 16);
    low16 = d & 0xFFFF;
    __repair_x_low16 = x * low16;
    rem1 = blo * low16; } while (0);
    if (y < __repair_x_low16)
    {
      y += low16;
      x--;
      if ((y >= d) && (y >= __repair_x_low16))
      {
        x--;
      }
      y += low16;
    }
    y -= x * low16;
    p1 = sub_080C389C(y, d);
    blo = sub_080C3824(y, d);
    y = (p1 << 16) | (alo & 0xFFFF);
    if (y < rem1)
    {
      blo--;
      y += low16;
      if ((y >= d) && (y >= rem1))
      {
        blo--;
      }
    }
    p1 = (x << 16) | blo;
    blo = y;
  }
  if (((s32) flag) < 0)
  {
    u32 t = -blo;
    u32 h = -p1;
    if (t != 0)
    {
      h--;
    }
    do { blo = t; } while (0); p1 = h;
  }
  return (s64) ((((u64) p1) << 32) | blo);
}

