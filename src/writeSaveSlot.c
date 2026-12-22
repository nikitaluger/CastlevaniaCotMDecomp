extern s8 calcSaveChecksum(void *a);
extern void copyToSram(void *a, void *b, s32 c);
extern s32 executeCompareFromStack(void *a, void *b, s32 c);
extern u8 *gSramSaveBase;
extern u8 gGameStatus[];
extern vu32 D_040000D4[];

/* Copies the 0x3D0-byte data block at gGameStatus into a stack buffer, writes
 * its checksum to byte 9, then copies/verifies it into slot arg0 of the
 * gSramSaveBase table, retrying up to ten times. */
/**
 * Writes the working save buffer to a SRAM save slot. Copies gGameStatus into a stack buffer, stores
 * its checksum, then copies and verifies the block in SRAM, retrying up to 10 times.
 */
void writeSaveSlot(u8 slotIndex)
{
    u8 saveBlock[0x3D0];
    u8 **saveBasePtr = &gSramSaveBase;
    u32 slotOffset = ((slotIndex * 0xF) * 4 + slotIndex) * 0x10;
    u8 *sramDest;
    vu32 *dma3;
    u8 *saveSrc;
    u32 retry;

    slotOffset += 0x10;
    sramDest = *saveBasePtr + slotOffset;

    saveSrc = gGameStatus;
    dma3 = D_040000D4;
    dma3[0] = (u32)saveSrc;
    dma3[1] = (u32)saveBlock;
    dma3[2] = 0x840000F4;
    dma3[2];

    saveBlock[9] = calcSaveChecksum(saveBlock);

    retry = 0;
    while (retry <= 9) {
        copyToSram(saveBlock, sramDest, 0x3D0);
        if (executeCompareFromStack(saveBlock, sramDest, 0x3D0) == 0)
            break;
        retry++;
    }
}
