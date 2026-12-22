extern u32 divideUnsigned(u32, u32);
extern u32 remainderU8(u32, u32);
s64 sub_080C3218(u32 p0, u32 p1, u32 p2, u32 p3)
{
    
    
    
  u32 flag;
  u32 alo;
  
  u32 __repair_phase_bhi;
  u32 blo;
  flag = 0;
  blo = p2;
  alo = p0; __repair_phase_bhi = p3;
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
        do { sh = 32 - (tab[d >> sh] + sh); } while (0);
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
        do { sh = 32 - (tab[d >> sh] + sh); } while (0);
    }
    if (sh != 0)
    {
      do
      {
        u32 temp;
        temp = p1 << sh;
        d = d << sh;
        p1 = temp | (alo >> (32 - sh));
        alo = alo << sh;
      }
      while (0);
    }
    rem1 = remainderU8(p1, d);
    x = divideUnsigned(p1, d);
    do { y = (rem1 << 16) | (alo >> 16);
    low16 = d & 0xFFFF;
    p2 = x * low16;
    rem1 = blo * low16; } while (0);
    loop_goto_1:
    {
 if (y < p2)
    {
      y += low16;
      x--;
      if ((y >= d) && (y >= p2))
      {
        x--;
      }
      y += low16;
    }
    }
    if (0)
    {
        goto loop_goto_1;
    }
    __repair_phase_bhi = x * low16; y -= __repair_phase_bhi;
    p1 = remainderU8(y, d);
    blo = divideUnsigned(y, d);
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
    u32 h;
    flag = -blo;
    h = -p1;
    if (flag != 0)
    {
      h--;
    }
     p1 = h;  blo = flag;
  }
  return (s64) ((((u64) p1) << 32) | blo);
}

