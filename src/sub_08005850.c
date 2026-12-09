s32 sub_08005850(s32 a0, s32 a1_in)
{
  s32 a1;
    s32 x = a0;
    s32 shift;
    u32 mask;
  a1 = a1_in;

    if (x == 0) return 0;
    shift = 16;
    if (x < 0) {
        while ((0xFFFF0000 & ~x) != 0) {
            x = x >> 1;
            shift--;
        }
    } else {
        mask = (u32)(a1 & 0x8000) + 0xFFFF0000u;
        while ((x & (s32)mask) != 0) {
            x = x >> 1;
            shift--;
        }
    }
    return (x * a1) >> shift;
}
