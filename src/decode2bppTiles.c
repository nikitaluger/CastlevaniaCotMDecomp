extern u8 gCameraState[];

/* Decode 2bpp tile data into 8bpp using a 4-entry palette lookup table derived from gCameraState. */ void decode2bppTiles(u8 tilesPerRow, u8 numRows, u8 shift, u8 *src, u8 *dst)
{
    u8 sp[4];
    u32 i, j, k;
    u8 shifted;
    u8 idx;
    s32 out = 0, in = 0;

    sp[0] = (gCameraState[0x1439] << 4) | gCameraState[0x1439];
    sp[1] = (gCameraState[0x1439] << 4) | gCameraState[0x143A];
    sp[2] = (gCameraState[0x143A] << 4) | gCameraState[0x1439];
    sp[3] = (gCameraState[0x143A] << 4) | gCameraState[0x143A];

    for (i = 0; i < numRows; i++) {
        shifted = (u8)(src[in] << shift);
        for (j = 0; j < tilesPerRow; j++) {
            idx = (shifted & 0xC0) >> 6;
            dst[out] = sp[idx];
            out++;
            shifted = (u8)(shifted << 2);
        }
        k = in + 1;
        out += 4 - tilesPerRow;
        in = k;
    }
}
