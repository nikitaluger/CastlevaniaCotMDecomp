void sub_08000520(void);
void sub_08000D6C(void);
void sub_080C03A4(void);
void sub_08003AA0(void);
void sub_08006268(void);
void sub_080036CC(void);
void sub_08010158(void);
void sub_08057C8(u32);
void sub_08002B80(u32);
void sub_080007D8(void);
void sub_080C2F34(u32);
void sub_08016F8(u32);
void sub_080057D4(void);
void sub_08006C8(void);
void sub_0802EA8(void);
void sub_080349C(void);
void sub_08000F64(void);

void sub_0800022C(void)
{
    struct { u32 zero; u16 half; } l;
    volatile u16 *reg = (volatile u16 *)0x04000204;
    u32 dest;

    *reg |= 0x4000;
    *reg |= 0x14;
    *reg |= 0xA0;
    *reg |= 0x500;
    sub_08000520();

    l.zero = 0;
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;

        dma[0] = (u32)&l.zero;
        dest = 0x03000000;
        dma[1] = dest;
        dma[2] = 0x85001F80;
        (void)dma[2];

        l.zero = 0;
        dma[0] = (u32)&l.zero;
        dma[1] = 0x02000000;
        dma[2] = 0x85010000;
        (void)dma[2];

        l.half = 0;
        dma[0] = (u32)&l.half;
        dma[1] = 0x06000000;
        dma[2] = 0x8100C000;
        (void)dma[2];

        l.zero = 0;
        dma[0] = (u32)&l.zero;
        dma[1] = 0x07000000;
        dma[2] = 0x85000100;
        (void)dma[2];

        l.half = 0x7FFF;
        dma[0] = (u32)&l.half;
        dma[1] = 0x05000000;
        dma[2] = 0x81000200;
        (void)dma[2];

        {
            volatile u8 *cam = (volatile u8 *)0x02021E90;
            *(volatile u16 *)(cam + 0x554) = 1;

            sub_08000D6C();
            sub_080C03A4();

            {
                volatile u32 *p = (volatile u32 *)0x0866C1A4;
                s32 diff = (s32)(p[1] - p[0]);
                if (diff > 0) {
                    dma[0] = p[0];
                    dma[1] = dest;
                    dma[2] = 0x84000000u | (u32)(diff >> 2);
                    (void)dma[2];
                }
            }

            dma[0] = 0x03000880;
            dma[1] = 0x03007FFC;
            dma[2] = 0x04000200;
            (void)dma[2];
            *(volatile u32 *)0x04000200 = 0x03007FFC;

            {
                volatile u16 *ime = (volatile u16 *)0x04000208;
                *ime &= 0x7FFF;
                *(volatile u16 *)0x04000004 = 1;
                *ime |= 1;
                *ime |= 0x10;
                *ime |= 0x200;
                *ime |= 4;
                *ime |= 0x2000;
                *(volatile u16 *)0x04000004 |= 8;
                *(volatile u16 *)0x36F = 0;
            }

            sub_08003AA0();
            sub_08006268();
            sub_080036CC();
            sub_08010158();
            sub_08057C8(0x146C);
            sub_08002B80(0);
            sub_080007D8();

            for (;;) {
                sub_080007D8();
                {
                    volatile u32 *c = (volatile u32 *)(cam + 0x146C);
                    u32 v = *c & 0x00070008;
                    if (v == 0x00070008) v = 0xFF;
                    sub_080C2F34(v);
                    sub_08016F8(*(volatile u32 *)0x02025B80);
                    *(volatile u16 *)(c - 0x146C) = *(volatile u16 *)0x34BC;
                }
                do { do { if ((s32)((u32)*(volatile u16 *)(cam + 0x12) << 16) >=
                    (s32)((u32)*(volatile u16 *)(cam + 0x10) << 16)) {
                    if ((s32)((u32)*(volatile u16 *)(cam - 0x146C + 0x12) << 16) >=
                        (s32)((u32)*(volatile u16 *)(cam - 0x146C + 0x10) << 16)) {
                        *(volatile u16 *)(cam + 0x12) = 0xFFFF;
                        if ((s32)((u32)*(volatile u16 *)(cam + 0x12) << 16) < 0) {
                            sub_080057D4();
                            if ((s32)((u32)*(volatile u16 *)(cam + 0x12) << 16) >= 0) {
                                *(volatile u16 *)(cam + 0x12) = 0;
                                *(volatile u32 *)(cam + 8) += 1;
                                sub_08006C8();
                                sub_0802EA8();
                                sub_080349C();
                                sub_08000F64();
                                *(volatile u16 *)(cam + 0x14) += 1;
                            }
                        }
                    }
                } } while (0); } while (0);
            }
        }
    }
}
