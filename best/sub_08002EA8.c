void sub_08002EA8(void)
{
    u32 *base;
    u32 *flagp;
    u32 val;
    u16 lo;
    base = (u32 *)0x02021E90;
    flagp = base + 0x156;
    val = *flagp;
    lo = *(u16 *)flagp;

    if (lo != 0 && (val & 0xFFFF0000) != 0)
    {
        vu32 *dma;
        dma = (vu32 *)0x040000D4;
        dma[0] = (u32)(base + 0x157);
        dma[1] = 0x05000000;
        dma[2] = 0x80000200;
    }
    else
    {
        u32 *base2;
        u32 *flagp2;
        u32 val2;
        u16 lo2;
        base2 = base;
        flagp2 = base2 + 0x156;
        val2 = *flagp2;
        lo2 = *(u16 *)flagp2;
        if (lo2 != 0)
        {
            vu32 *dma;
            dma = (vu32 *)0x040000D4;
            dma[0] = (u32)(base2 + 0x157);
            dma[1] = 0x05000000;
            dma[2] = 0x80000100;
        }
        else if ((val2 & 0xFFFF0000) != 0)
        {
            vu32 *dma;
            dma = (vu32 *)0x040000D4;
            dma[0] = (u32)(base + 0x1D7);
            dma[1] = 0x05000200;
            dma[2] = 0x80000100;
        }
    }
}
