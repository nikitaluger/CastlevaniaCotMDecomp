extern vu16 D_0200E280;
extern vu32 D_0200E284;
extern vu8 D_0200E288;
extern vu16 gCrossfadeGfxState;

/* Restore the saved graphics state from the 0x02021E90 work buffer, then use
 * DMA3 to copy a VRAM block back to 0x0200E290 and several object-tile blocks
 * to the buffers around 0x0201E290. */
/* Restore the saved graphics state from the 0x02021E90 work buffer, then use DMA3 to copy a VRAM block back to 0x0200E290 and several object-tile blocks to the buffers around 0x0201E290. */ void restoreCrossfadeGraphics(void) {
    u32 srcBuffer;
    u8 *destBuffer;
    vu32 *stateWord;
    vu8 *stateByte;
    vu32 *dma3;

    D_0200E280 = gCrossfadeGfxState;
    stateWord = &D_0200E284;
    srcBuffer = 0x02021E90;
    *stateWord = *(vu32 *)(srcBuffer + 0x125C);
    stateByte = &D_0200E288;
    *stateByte = *(vu8 *)(srcBuffer + (0x9B << 5));

    dma3 = (vu32 *)0x040000D4;
    dma3[0] = 0xC0 << 19;
    dma3[1] = (u32)0x0200E290;
    dma3[2] = 0x80008000;
    (void)dma3[2];

    dma3[0] = srcBuffer + 0x1260;
    destBuffer = (u8 *)0x0201E290;
    dma3[1] = (u32)destBuffer;
    dma3[2] = 0x84000010;
    (void)dma3[2];

    dma3[0] = srcBuffer + ((0x9B << 5) - 0xC0);
    dma3[1] = (u32)(destBuffer + 0x40);
    dma3[2] = 0x84000010;
    (void)dma3[2];

    dma3[0] = srcBuffer + ((0x9B << 5) - 0xC0 + 0x40);
    dma3[1] = (u32)(destBuffer + 0x80);
    dma3[2] = 0x84000010;
    (void)dma3[2];

    dma3[0] = srcBuffer + ((0x9B << 5) - 0xC0 + 0x80);
    destBuffer += 0xC0;
    dma3[1] = (u32)destBuffer;
    dma3[2] = 0x84000010;
    (void)dma3[2];

    dma3[0] = srcBuffer + (0xA3 << 5);
    dma3[1] = (u32)0x0201E390;
    dma3[2] = 0x84000003;
    (void)dma3[2];
}
