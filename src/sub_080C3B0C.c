void sub_080C3B0C(u16 *dst, u16 *end, s32 idx, u16 val)
{
    dst += (s16)idx;
    *dst = val;
    dst++;
    while (dst < end) {
        *dst = 0;
        dst++;
    }
}
