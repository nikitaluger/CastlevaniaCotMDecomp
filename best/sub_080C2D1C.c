struct FConv { s32 type; s32 sign; s32 exp; s32 mant; };
s32 packFloatBits(struct FConv *);

s32 sub_080C2D1C(s32 a0_in)
{
  s32 a0;
    struct FConv s;
  a0 = a0_in;

    s.type = 3;
    s.sign = (u32)a0 >> 31;
    if (a0 == 0) {
        s.type = 2;
    } else {
        s.exp = 30;
        if (s.sign) {
            if (a0 == (s32)0x80000000) return (s32)0xCF000000;
            s.mant = -a0;
        } else {
            s.mant = a0;
        }
        while ((u32)s.mant <= 0x3FFFFFFFu) {
          s.mant = s.mant << 1;
          s.exp = s.exp - 1;
      }
    }
    return packFloatBits(&s);
}
