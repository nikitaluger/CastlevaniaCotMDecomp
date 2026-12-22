extern s8 calcSaveChecksum(void *a);
extern void copyToSram(void *a, void *b, s32 c);
extern s32 executeCompareFromStack(void *a, void *b, s32 c);
extern u8 *gSramSaveBase;
extern u8 gGameStatus[];
extern vu32 D_040000D4[];

/* Copies the 0x3D0-byte data block at gGameStatus into a stack buffer, writes
 * its checksum to byte 9, then copies/verifies it into slot arg0 of the
 * gSramSaveBase table, retrying up to ten times. */
void sub_08010320(u8 slot)
{
    u8 block[0x3D0];
    u8 **slotTable = &gSramSaveBase;
    u32 offset = ((slot * 0xF) * 4 + slot) * 0x10;
    u8 *dst;
    vu32 *dma;
    u8 *src;
    u32 attempt;

    offset += 0x10;
    dst = *slotTable + offset;

    src = gGameStatus;
    dma = D_040000D4;
    dma[0] = (u32)src;
    dma[1] = (u32)block;
    dma[2] = 0x840000F4;
    dma[2];

    block[9] = calcSaveChecksum(block);

    attempt = 0;
    while (attempt <= 9) {
        copyToSram(block, dst, 0x3D0);
        if (executeCompareFromStack(block, dst, 0x3D0) == 0)
            break;
        attempt++;
    }
}
