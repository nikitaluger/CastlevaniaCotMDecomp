u64 packDouble(void *w);
typedef union { u64 bits; struct { u32 lo; u32 hi; } part; } FloatMantissa;
typedef struct { s32 type; u32 sign; u32 exp; FloatMantissa mantissa; } SoftFloatWork;

/* Convert a 32-bit integer to the game's software-float value: build a
 * normalised mantissa/exponent work record and hand it to the packer, with
 * zero becoming type 2 and INT_MIN folding to the constant 0xC1E00000. */
u64 convertIntToDouble(u32 value)
{
  volatile SoftFloatWork work;
  u32 signBit;
  work.type = 3;
  signBit = value >> 31;
  work.sign = signBit;
  if (value == 0)
  {
    work.type = 2;
  }
  else
  {
    work.exp = 60;
    if (signBit != 0)
    {
      if (value == 0x80000000U)
        return 0xC1E00000ULL;
      work.mantissa.bits = (u64)(s64)(-(s32)value);
    }
    else
    {
      work.mantissa.bits = (u64)(s64)(s32)value;
    }
    if (work.mantissa.part.hi <= 0x0FFFFFFFU)
    {
      u32 mantissaLimit = 0x0FFFFFFFU;
      u32 exponent = work.exp;
      do
      {
        work.mantissa.bits <<= 1;
        exponent--;
      } while (work.mantissa.part.hi <= mantissaLimit);
      work.exp = exponent;
    }
  }
  return packDouble((void *)&work);
}
