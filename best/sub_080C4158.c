extern u32 D_086660A4[];
u32 sub_080C4158(s32 arg0)
{
    s32 v = arg0 + 4;
    v &= 0x7FFF;
    v >>= 4;
    return D_086660A4[(unsigned short)v];
}
