u8 *sub_08001034(void)
{
    u8 *end;
    u8 *p;

    end = (u8 *)0x02021EA8;
    p = end;
    p = p + 8;
    end = end + 0x100;
    for (; p < end; p += 8) {
        if (*(u32 *)p == 0) {
            return p;
        }
    }
    return 0;
}
