extern u8 gCameraState[];
s32 postDisplaySprite(void *listKey, void *x, void *y, u32 value, u32 category);
void resetMapRender(void);
void setScreenTransition(u8 value);
void setLayerTilemap(u8 layer, u16 tileOffset);
void sub_0805FEC8(u16);
s32 sub_080610D0(void);
s32 sub_08061084(void);

s32 sub_0806080C(void)
{
    u8 *base = gCameraState;
    u8 **scriptPtr = (u8 **)(base + 0x1454);
    u8 *p;
    u8 *p1;
    u32 low;
    u32 high_1;
    u32 high_2;
    u32 *srcTable;

    p = *scriptPtr;
    p1 = p + 1;
    *scriptPtr = p1;
    high_1 = p[1];
    low = high_1 & 0xF;
    high_2 = high_1 >> 4;
    *scriptPtr = p1 + 1;

    if (low == 0xF) {
        sub_080610D0();
        sub_08061084();
        return 2;
    }

    gCameraState[0x145D] = low + 1;
    base[0x145E] = 0;
    base[0x1460] = 0;
    base[0x1464] = 0;
    base[0x1462] = 0;
    base[0x1466] = 0;

    srcTable = *(u32 **)(0x0866EAE0 + high_2 * 4);
    postDisplaySprite((void *)1, (void *)*(u32 *)((u8 *)srcTable + low * 4), (void *)0x05000080, 32, 16);

    srcTable = *(u32 **)(0x0866EADC + high_2 * 4);
    postDisplaySprite((void *)1, (void *)*(u32 *)((u8 *)srcTable + low * 4), (void *)(0x06001000 + ((*(u16 *)(base + 0x1262) & 0xC) << 12)), 0x600, 16);

    {
        vu32 *dma = (vu32 *)0x040000D4;
        u32 buf[42];
        u8 *src = base + 0x13B8;
        dma[0] = (u32)src;
        dma[1] = (u32)buf;
        dma[2] = 0x8400002A;
        dma[2];

        resetMapRender();
        setScreenTransition(0);
        setLayerTilemap(0, 0xB0);
        sub_0805FEC8(*(u16 *)(0x080D9A80 + low * 2));

        dma[0] = (u32)buf;
        dma[1] = (u32)src;
        dma[2] = 0x8400002A;
        dma[2];
    }

    return 2;
}
