u32 sub_08003618(u32 arg0)
{
    u32 local;
    volatile u32 *dma;
    local = 0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&local;
    dma[1] = arg0;
    dma[2] = 0x8500000B;
    return dma[2];
}
