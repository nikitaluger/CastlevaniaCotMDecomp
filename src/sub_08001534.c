extern u8 *D_02025B74;

u8 *sub_08001534(u32 key, u32 offset)
{
    u8 *p = (u8 *)offset;
    u32 match = key & 0x3FFF;
    p += 0xBC;

    while (p < D_02025B74)
    {
        if ((*(u16 *)p & 0x3FFF) == match)
            return p;

        p += 0xBC;
    }

    return 0;
}
