void sub_080C02B0(u32 arg0, u8 *arg1)
{
    u8 v = 0;

    arg1[0x16] = v;
    arg1[0x1A] = v;
    v = arg1[0x18];
    if (v == 0)
        v = 0x0C;
    else
        v = 0x03;
    arg1[0] |= v;
}

