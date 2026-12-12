extern u32 D_086680A4[];
u32 sub_080C4174(s32 arg0)
{
    s32 v = arg0 + 8;
    v &= 0xFFFF;
    v >>= 4;
    return D_086680A4[(unsigned short)v];
}
