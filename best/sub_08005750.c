u32 sub_08005750(u32 arg0)
{
    u32 a;
    u32 b;
    u32 c;
    u32 v1;
    c = arg0 & 0xFF;
    a = *(u32 *)0x02025FE4;
    a *= c;
    b = arg0 & 0xFF00;
    c = *(u32 *)0x02025BC4;
    b >>= 5;
    a <<= 3;
    a += c;
    b += a;
    v1 = (arg0 & 0x1F0000) >> 16;
    return *(u32 *)b + (((v1 << 1) + v1) << 2);
}
