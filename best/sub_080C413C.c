extern u32 D_0866A420[];
u32 sub_080C413C(s32 arg0)
{
    s32 v = arg0 + 8;
    v &= 0xFFFF;
    v >>= 4;
    return D_0866A420[(unsigned short)v];
}
