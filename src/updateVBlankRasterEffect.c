/* Scanline/raster effect state kept in the shared work area at 0x02021E90. */
struct RasterEffectState {
    u8 _0[0x1361];
    u8 active;      /* 0x1361: enabled flag, 4 while the effect runs */
    u8 _1[0x1368 - 0x1362];
    u8 scanline;    /* 0x1368: current scanline counter */
    u8 mode;        /* 0x1369: effect mode (0, 0x48 or 0x50) */
};
extern struct RasterEffectState gCameraState;

/*
 * VBlank raster-effect handler: wait for VBlank, program BG0's horizontal and
 * vertical scroll for the current effect mode, then set the VCOUNT compare
 * line from the effect's scanline counter.
 */
void updateVBlankRasterEffect(void) {
    u8 bgScrollMode, scanlineByte, timingMode;
    u32 scanlineCounter;

    while (!(*(vu8 *)0x04000004 & 2)) { }
    *(vu16 *)0x04000000 &= 0xFEFF;
    bgScrollMode = gCameraState.mode;
    switch (bgScrollMode) {
    case 0:
        *(vu16 *)0x04000010 = bgScrollMode;
        *(vu16 *)0x04000012 = 0x190;
        break;
    case 0x50:
        *(vu16 *)0x04000010 = 0;
        *(vu16 *)0x04000012 = 0x140;
        break;
    case 0x48:
        *(vu16 *)0x04000010 = 0;
        *(vu16 *)0x04000012 = 0x19C;
        break;
    }
    scanlineCounter = gCameraState.scanline;
    scanlineByte = (u8)scanlineCounter;
    if (scanlineByte == 0) {
        gCameraState.active = scanlineByte;
        return;
    }
    gCameraState.active = 4;
    timingMode = gCameraState.mode;
    switch (timingMode) {
    case 0:
    case 0x50:
        *(vu8 *)0x04000005 = gCameraState.mode + 0x26 - gCameraState.scanline - 1;
        break;
    case 0x48:
        *(vu8 *)0x04000005 = ~(u8)scanlineCounter + 0x4E;
        break;
    }
}
