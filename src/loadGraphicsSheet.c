/* Load a graphics sheet: decompress tiles into VRAM, fill a VRAM block with
 * 0x8080 through DMA3, copy tile data over it, then upload its palette. */
extern void decompressToVram(void *, void *);
extern void uploadSheetPalette(void *);
extern u8 gCameraState[];

/**
 * Loads the graphics sheet used by this effect: it decompresses the sheet's tiles into VRAM, fills a
 * VRAM block with the 0x8080 pattern through DMA3, copies the sheet's tile data over that block, and
 * uploads the sheet's palette.
 */
void loadGraphicsSheet(void)
{
    u16 fillHalfword;
    u16 *fillSource;
    vu32 *dmaRegs;
    u32 vramDstOffset;
    u32 vramDest;

    decompressToVram((void *)0x083C71A4, (void *)0x0600E000);
    fillSource = &fillHalfword;
    *fillSource = 0x8080;
    dmaRegs = (vu32 *)0x040000D4;
    dmaRegs[0] = (u32)fillSource;
    vramDstOffset = 0x12F4;
    vramDest = *(u32 *)(gCameraState + vramDstOffset);
    dmaRegs[1] = vramDest;
    dmaRegs[2] = 0x81002000;
    (void)dmaRegs[2];
    dmaRegs[0] = (u32)0x083C6BA4;
    dmaRegs[1] = vramDest;
    dmaRegs[2] = 0x80000080;
    (void)dmaRegs[2];
    uploadSheetPalette((void *)0x083C6B84);
}
