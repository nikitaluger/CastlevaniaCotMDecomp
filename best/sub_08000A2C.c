u32 sub_08000A2C(u32 arg0)
{
    u32 base = 0x02004000;
    u32 *p = (u32 *)(base + (((arg0 << 1) + arg0) << 2));
    u32 zero = 0;
    *(u16 *)p = zero;
    return zero;
}
