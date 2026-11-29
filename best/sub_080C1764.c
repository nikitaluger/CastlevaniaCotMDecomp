typedef union 
{
  u64 bits;
  struct 
  {
    u32 lo;
    u32 hi;
  } part;
} FloatMantissa;
typedef struct 
{
  s32 type;
  u32 sign;
  u32 exp;
  FloatMantissa mantissa;
} SoftFloatWork;
extern u64 sub_080C395C(u64 val, u32 sh);
inline static u64 inline_fn(u64 arg0)
{
  return arg0 << 32;
}

u64 sub_080C1764(const SoftFloatWork *work)
{
  u32 r4;
  u32 r5;
  u32 r5_1;
  u32 r7;
  u32 r6;
  u32 r2;
  u32 r0;
  u32 r1;
  u32 r3;
  r4 = work->mantissa.part.lo;
  r5 = work->mantissa.part.hi;
  {
    r7 = work->sign;
  }
  {
    r6 = 0;
  }
  r2 = 0;
  r0 = work->type;
  if (r0 > 1)
  {
    r7 <<= 31;
    goto loc_80C179C;
  }
  r6 = 0x7FF;
  r2 = 0;
  r3 = 0x80000;
  r0 = r4;
  r1 = r5;
  r1 |= r3;
  goto loc_80C1854;
  loc_80C179C:
  if (r0 == 4)
  {
    goto loc_80C17F0;
  }

  r4 = 0;
  if (r0 == 2)
  {
    r5 = 0;
    goto loc_80C1858;
  }
  r0 = r5 | r4;
  if (r0 == 0)
  {
    goto loc_80C1858;
  }
  r0 = work->exp;
  if (((s32) r0) >= (-1022))
  {
    goto loc_80C17E6;
  }
  r2 = (-1022) - ((s32) r0);
  if (r2 > 56)
  {
    r5 = 0;
    r4 = 0;
    goto loc_80C184A;
  }
  r1 = r5;
  r5_1 = r4;
  {
    volatile u64 staging = (((u64) r1) << 32) | r5_1;
    u64 mantissa = sub_080C395C(staging, r2);
    r5_1 = (u32) (mantissa >> 32);
    r4 = (u32) mantissa;
  }
  r6 = 0;
  r2 = 0;
  goto loc_80C184A;
  loc_80C17E6:
  r4 = work->exp;

  if (((s32) r4) <= 1023)
  {
    goto loc_80C17FC;
  }
  r4 = 0;
  r5 = 0;
  r6 = 0x7FF;
  r2 = 0;
  goto loc_80C1852;
  loc_80C17FC:
  r6 = ((s32) work->exp) + 1023;

  r1 = r5;
  r5 = r4;
  {
    u64 mantissa;
    mantissa = (((u64) r1) << 32) | r5;
    mantissa >>= 8;
    r5 = (u32) (mantissa >> 32);
    r4 = (u32) mantissa;
  }
  r5 &= 0xFFFFF;
  r2 = 0;
  goto loc_80C1852;
  loc_80C17F0:
  r5 = 0;

  r6 = 0;
  r4 = 0;
  r2 = 0;
  loc_80C184A:
  ;

  ;
  ;
  loc_80C1852:
  ;

  ;
  ;
  loc_80C1854:
  ;

  ;
  ;
  loc_80C1858:
  if (r5 & 0x200000)
  {
    r5 >>= 1;
    r5 |= (r4 & 1) << 31;
    r4 >>= 1;
    r6 += 1;
  }

  r1 = r5 & 0xFFFFF;
  r1 |= r6 << 20;
  r0 = r4;
  {
    {
      do
      {
        {
          r7 <<= 31;
        }
      }
      while (0);
    }
  }
  r1 |= r7;
  return inline_fn((u64) r1) | r0;
}
