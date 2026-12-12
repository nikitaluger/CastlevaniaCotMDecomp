void sub_080C0DF0(u8 *p)
{
  u32 x;
  u32 a;
  u32 y;
  u32 b;
  u32 v;
  u32 temp;
  do { temp = (u32) p[2] << 24; (void)&x;
  x = temp; } while (0);
  a = x >> 24;
  do { y = (u32) p[3] << 24; } while (0);
  b = y >> 24;
  if (a >= b)
  {
    if ((x >> 25) >= b)
    {
      p[0x1B] = 0x0F;
      goto clamp;
    }
  }
  else if ((y >> 25) >= a)
  {
    p[0x1B] = 0xF0;
    goto clamp;
  }
  p[0x1B] = 0xFF;
  v = ((u32) p[3] + p[2]) >> 4;
  goto store;
clamp:
  v = ((u32) p[3] + p[2]) >> 4;
  p[0xA] = v;
  if (v > 0xF)
  {
    v = 0xF;
  }
store:
  p[0xA] = v;
  p[0x19] = (p[6] * p[0xA] + 0xF) >> 4;
  p[0x1B] = p[0x1C] & p[0x1B];
}
