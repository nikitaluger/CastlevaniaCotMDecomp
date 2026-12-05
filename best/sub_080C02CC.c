u8 sub_080C02CC(u32 unused, u8 *arg1)
{
    u8 *p;

    p = *(u8 **)(arg1 + 0x40);
    *(u8 **)(arg1 + 0x40) = p + 1;
    return *p;
}
