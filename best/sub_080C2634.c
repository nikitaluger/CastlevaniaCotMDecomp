typedef struct 
{
  u32 cls;
  u32 sign;
  u32 exp;
  u32 man;
} FloatParts;
inline static u32 clsLe1(FloatParts *p)
{
  return p->cls <= 1;
}

inline static u32 clsEq4(FloatParts *p)
{
  return p->cls == 4;
}

inline static u32 clsEq2(FloatParts *p)
{
  return p->cls == 2;
}

inline static u32 inline_fn(u32 arg0)
{
  return arg0;
}

FloatParts *sub_080C2634(FloatParts *a, FloatParts *b, FloatParts *out)
{
  u32 n;
  s32 diff;
  s32 d;
  u32 signB;
  u32 signA;
  u32 manB;
  u32 manA;
  u32 expB;
  u32 expA;
  if (clsLe1(a))
  {
    a->sign = 0;
    return a;
  }
  if (clsLe1(b))
  {
    return b;
  }
  if (clsEq4(a))
  {
    if (!clsEq4(b))
    {
      return a;
    }
    if (a->sign == b->sign)
    {
      return a;
    }
    return (FloatParts *) 0x02021E68;
  }
  if (clsEq4(b))
  {
    return b;
  }
  if (clsEq2(b))
  {
    if (!clsEq2(a))
    {
      return a;
    }
    *out = *a;
    out->sign = a->sign & b->sign;
    return out;
  }
  if (clsEq2(a))
  {
    return b;
  }
  expA = a->exp;
  expB = b->exp;
  manA = a->man;
  manB = b->man;
  d = (s32) (expA - expB);
  if (d < 0)
  {
    d = -d;
  }
  if (d <= 31)
  {
    signA = a->sign;
    signB = b->sign;
    if (expA > expB)
    {
      n = expA - expB;
      do
      {
        n--;
        manB = (manB >> 1) | (manB & 1);
      }
      while (n != 0);
      expB = expA;
    }
    else
    {
      n = expB - expA;
    }
    if (expB > expA)
    {
      do
      {
        n--;
        manA = (manA & 1) | (manA >> 1);
      }
      while (n != 0);
      expA = expB;
    }
  }
  else
  {
    if (expA > expB)
    {
      manB = 0;
    }
    else
    {
      expA = expB;
      manA = 0;
    }
    signA = a->sign;
    signB = b->sign;
  }
  if (signA != signB)
  {
    if (signA != 0)
    {
      diff = ((s32) manB) - ((s32) manA);
    }
    else
    {
      diff = ((s32) manA) - ((s32) manB);
    }
    if (diff >= 0)
    {
      out->sign = 0;
      out->exp = expA;
      out->man = (u32) diff;
    }
    else
    {
      out->sign = 1;
      out->exp = expA;
      out->man = (u32) (-diff);
    }
    while (inline_fn(out->man) <= 0x3FFFFFFu)
    {
      out->man <<= 1;
      out->exp--;
    }

  }
  else
  {
    out->sign = signA;
    out->exp = expA;
    out->man = manB + manA;
  }
  out->cls = 3;
  if (((s32) out->man) < 0)
  {
    out->man = (out->man >> 1) | (out->man & 1);
    out->exp++;
  }
  return out;
}

