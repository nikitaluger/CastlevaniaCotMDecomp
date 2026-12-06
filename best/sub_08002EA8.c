extern u8 gCameraState[];

typedef struct {
    u16 h;
    u16 top;
    s32 next;
} Entry8;

s32 sub_08002EA8(void) {
    Entry8 *base;
    s32 w;
    u16 h;

    base = (Entry8 *)gCameraState;
    w = *(volatile s32 *)&((volatile Entry8 *)base)[0xAB];
    h = ((volatile Entry8 *)base)[0xAB].h;
    if ((h != 0) && ((w & 0xFFFF0000) != 0)) {
        volatile u32 *dma;
        dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)((u8 *)base + 0x55C);
        dma[1] = 0x05000000;
        dma[2] = 0x80000200;
        return dma[2];
    }
    w = *(volatile s32 *)&((volatile Entry8 *)base)[0xAB];
    h = ((volatile Entry8 *)base)[0xAB].h;
    if (h != 0) {
        volatile u32 *dma;
        dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)((u8 *)base + 0x55C);
        dma[1] = 0x05000000;
        dma[2] = 0x80000100;
        return dma[2];
    }
    if ((w & 0xFFFF0000) != 0) {
        volatile u32 *dma;
        dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)((u8 *)base + 0x75C);
        dma[1] = 0x05000200;
        dma[2] = 0x80000100;
        return dma[2];
    }
    return 0xFFFF0000;
}
