typedef union 
{
  u64 q;
  struct 
  {
    u32 lo;
    u32 hi;
  } w;
} U64Union;
u64 __muldi3(volatile u32 a0, volatile u32 a1, volatile u32 b0, volatile u32 b1)
{
  u32 al;
  u32 ah;
  u32 bl;
  u32 bh;
  u32 p00;
  u32 p01;
  u32 p10;
  u32 p11;
  
  u32 hi;
  u32 lo;
  u32 t0 = a0;
  u32 mask;
  u32 t1;
  U64Union u;
  mask = 0xFFFF;
  al = t0 & mask; ah = t0 >> 16;
  t1 = b0;
  bl = t1 & mask; bh = t1 >> 16;
 do { p00 = al * bl; p10 = ah * bl; } while (0);
  do { do { p01 = al * bh; } while (0); } while (0);
  p11 = ah * bh;
  bh = (p01 + (p00 >> 16)); bh += p10;
  if (bh < p10)
  {
    p11 += 0x10000;
  }
  hi = p11 + (bh >> 16);
  lo = ((bh & mask) << 16) | (p00 & mask);
  u.w.lo = lo;
  {
    u32 c0;
    c0 = a0 * b1;
    t1 = a1 * b0;
    u.w.hi = (hi + c0) + t1;
  }
  return u.q;
}
