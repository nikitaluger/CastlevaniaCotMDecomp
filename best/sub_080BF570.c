void sub_080BF570(void)
{
    u8 *savedState = (u8 *)0x02021E90;
    vu8 *dispStat = (vu8 *)0x04000004;
    vu16 *bldcnt = (vu16 *)0x04000050;
    vu16 *bldy = (vu16 *)0x04000054;
    u32 vblankBit = 2;
    u32 i = 0;

    do {
        u32 offset = i * 2;
        u32 next;
        u16 bldyValue;
        if (*(u16 *)(0x020231F4 + offset) == 0xFF) {
            u32 stat = *dispStat & vblankBit;
            next = i + 1;
            if (stat == 0) {
                u32 mask = 2;
                do {
                    stat = *(vu8 *)0x04000004;
                } while ((stat & mask) == 0);
            }
            *(vu16 *)0x04000010 = *(u16 *)0x0202323A;
            *(vu16 *)0x04000012 = *(u16 *)(savedState + 0x13AC);
            *bldcnt = *(u16 *)(savedState + 0x13A6);
            bldyValue = *(u16 *)(savedState + 0x13A8);
            do { *bldy = bldyValue; } while (0);
        } else {
            u16 *win0;
            u32 stat;
            if (i >= *(u8 *)(savedState + 0x13B0)) {
                win0 = (u16 *)(savedState + 0x13B4);
            } else {
                win0 = (u16 *)(savedState + 0x13B2);
            }
            stat = *dispStat & vblankBit;
            next = i + 1;
            if (stat == 0) {
                u32 mask = 2;
                do {
                    stat = *(vu8 *)0x04000004;
                } while ((stat & mask) == 0);
            }
            *(vu16 *)0x04000010 = *win0;
            *(vu16 *)0x04000012 = *(u16 *)(0x020231F4 + offset);
            *bldcnt = 0x20FE;
            bldyValue = 6;
            do { *bldy = bldyValue; } while (0);
        }
        {
            u32 stat = *dispStat & vblankBit;
            if (stat != 0) {
                u32 mask = 2;
                do {
                    stat = *(vu8 *)0x04000004;
                } while ((stat & mask) != 0);
            }
        }
        i = next;
    } while (i <= 0x10);
}
