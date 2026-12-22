extern void decode2bppTiles(u8, u8, u8, void *, void *);
extern void uploadGfxTilesToVram(void);
extern void *D_086711E8[];

// Loads a 2bpp graphic into the work buffer at 0x02023248: ids 0-1 fill it with
// a flat nibble-duplicated palette pattern, other ids decompress a tile image
// from the D_086711E8 table. Then requests the DMA copy and advances the
// destination pointer/state counters.
/**
 * Loads a 2bpp tile graphic into the work buffer (ids 0-1 fill it with a flat nibble pattern, others
 * decompress from the D_086711E8 table), uploads it to VRAM for non-zero ids and advances the camera's
 * graphics index and destination offset.
 */
void loadTileGraphic(u16 gfxId) {
    u16 id = gfxId;
    u32 i;
    u8 *tileBuffer;
    u8 *pattern;

    switch (id) {
    case 0:
    case 1:
        i = 0;
        tileBuffer = (u8 *)0x02023248;
        pattern = (u8 *)(0x81 + (u32)tileBuffer);
        do {
            u8 *dst = (u8 *)(i + (u32)tileBuffer);
            u32 nibble = *pattern;
            *dst = (nibble << 4) | nibble;
            i++;
        } while (i <= 0x1F);
        break;
    default: {
        void **gfxTable = D_086711E8;
        s32 gfxIndex = (s32)id - 2;
        void *gfxSrc = gfxTable[gfxIndex];
        decode2bppTiles(4, 8, 0, gfxSrc, (void *)0x02023248);
        break;
    }
    }
    if (id != 0) uploadGfxTilesToVram();
    {
        u32 cameraState = (u32)0x02021E90;
        *(u8 *)(cameraState + 0x1443) += 1;
        *(s32 *)(cameraState + 0x1448) += 0x20;
    }
}
