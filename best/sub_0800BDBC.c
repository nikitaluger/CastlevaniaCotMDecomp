extern void sub_08000E98(s32, void *, void *, s32, s32);

void sub_0800BDBC(u8 *arg0, void *arg1, s32 arg2)
{
    u32 base;
    u32 *tile_1___;
    u32 *tile_2;
    u32 *tile_3;
    u32 *tile_1__;
    u32 *tile_1_;
    u32 col;
    volatile u32 *dma;
    u8 *dst = (u8 *)arg1;
    u8 *src = arg0;
    s32 sp8 = arg2;
    void *spC = dst;
    u32 sp4 = 0;
    u32 i;
    u8 *temp;

    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&sp4;
    dma[1] = (u32)spC;
    dma[2] = 0x850000C0;
    (void)((u32 *) dma)[2];

    for (i = 0; i <= 7; i++) {
        if ((i & 1) != 0) {
            base = *src;
            if (base != 0) {
                u32 j;
                base = (base - 1) << 4;
                for (j = 0; j <= 15; j++) {
                    u32 row;
                    row = (j >> 3) << 2;
                    col = (j & 7) << 2;
                    temp = (u8 *)0x0866CC18 + base;
                    tile_1_ = *(u32 **)(temp + row);
                    *dst++ = ((u8 *)tile_1_)[col + 0];
                    tile_1___ = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile_1___)[col + 1];
                    tile_1___ = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    tile_2 = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile_1___)[col + 2];
                    *dst++ = ((u8 *)tile_2)[col + 3];
                }
                for (j = 0; j <= 15; j++) {
                    u32 row;
                    row = ((j >> 3) + 2) << 2;
                    tile_3 = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    col = (j & 7) << 2;
                    *dst++ = ((u8 *)tile_3)[col + 0];
                    tile_1__ = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile_1__)[col + 1];
                }
                dst -= 2;
            } else {
                dst += 0x7E;
            }
        } else {
            if (base != 0) {
                base = (base - 1) << 4;
                dma[0] = *(u32 *)((u8 *)0x0866CC18 + base);
                dma[1] = (u32)dst;
                dma[2] = 0x84000008;
                (void)dma[2];
                dst += 0x20;
                dma[0] = *(u32 *)((u8 *)0x0866CC18 + base + 4);
                dma[1] = (u32)dst;
                dma[2] = 0x84000008;
                (void)dma[2];
                dst += 0x20;
                dma[0] = *(u32 *)((u8 *)0x0866CC18 + base + 8);
                dma[1] = (u32)dst;
                dma[2] = 0x84000008;
                (void)dma[2];
                dma[2] = 0x84000008;
                dst += 0x20;
                dma[0] = *(u32 *)((u8 *)0x0866CC24 + base);
                dma[1] = (u32)dst;
                (void)dma[2];
                dst -= 0x1E;
            } else {
                dst += 0x42;
            }
        }
        do { src++; } while (0);
    }
    sub_08000E98(1, spC, (void *)sp8, 0x300, 0x10);
}
