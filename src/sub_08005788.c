extern u8 D_02025BD0[];
extern u8 D_02025BC4[];
extern u8 D_02025FE4[];
extern u8 D_02025FDC[];
u32 sub_08005788(u32 arg0, u32 arg1, u32 arg2)
{
    u32 local;
    volatile u32 *dma;
    *(u32 *)D_02025BC4 = arg0;
    *(u32 *)D_02025FE4 = arg1;
    *(u32 *)D_02025FDC = arg2;
    local = 0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&local;
    dma[1] = (u32)D_02025BD0;
    dma[2] = 0x85000100;
    return dma[2];
}
