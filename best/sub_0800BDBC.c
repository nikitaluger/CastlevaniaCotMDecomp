extern void sub_08000E98(s32, void *, void *, s32, s32);

void sub_0800BDBC(u8 *arg0, void *arg1, s32 arg2)
{
    u32 base;
    u32 *tile;
    u32 *tile_1;
    volatile u32 *dma;
    u8 *src = arg0;
    u8 *dst = (u8 *)arg1;
    s32 sp8 = arg2;
    void *spC = dst;
    u32 sp4 = 0;
    u32 i;

    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&sp4;
    dma[1] = (u32)spC;
    dma[2] = 0x850000C0;
    (void)dma[2];

    for (i = 0; i <= 7; i++) {
        u8 id = *src;
        if ((i & 1) != 0) {
            if (id != 0) {
                u32 j;
                base = (id - 1) << 4;
                for (j = 0; j <= 15; j++) {
                    u32 row = (j >> 3) << 2;
                    u32 col = (j & 7) << 2;
                    tile = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile)[col + 0];
                    tile = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile)[col + 1];
                    tile_1 = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile_1)[col + 2];
                    tile = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile)[col + 3];
                }
                for (j = 0; j <= 15; j++) {
                    u32 row = ((j >> 3) + 2) << 2;
                    u32 col = (j & 7) << 2;
                    tile = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile)[col + 0];
                    tile = *(u32 **)((u8 *)0x0866CC18 + row + base);
                    *dst++ = ((u8 *)tile)[col + 1];
                }
                dst -= 2;
            } else {
                dst += 0x7E;
            }
        } else {
            if (id != 0) {
                base = (id - 1) << 4;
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
        src++;
    }
    sub_08000E98(1, spC, (void *)sp8, 0x300, 0x10);
}
