s32 copyToSram(void *, void *, s32);
s32 executeCompareFromStack(void *, void *, s32);

extern u32 gSramSaveBase;
extern vu32 D_040000D4[];

#define DMA_COPY_CTRL 0x84000004
#define DMA_FILL_CTRL 0x85000004

/* Copy 16 bytes from the WRAM table at 0x02025358 to the SRAM destination in
 * gSramSaveBase, retrying with a RAM-resident verify routine up to 10 times; if
 * every attempt fails, zero the buffer and the destination instead. */
/**
 * Copy the 16-byte save block from WRAM into SRAM by DMA, then verify the copy with a RAM-resident
 * compare routine, retrying up to ten times; if every attempt fails, zero the staging buffer and write
 * the zeros over the save destination instead.
 */
void verifySaveDataCopy(void)
{
    u8 buffer[0x14];
    u32 verifyResult = 0;
    u32 dest = gSramSaveBase;
    u32 retry;
    u32 sourceAddr = 0x02025358;
    vu32 *dmaRegs = D_040000D4;

    dmaRegs[0] = sourceAddr;
    dmaRegs[1] = (u32)buffer;
    dmaRegs[2] = DMA_COPY_CTRL;
    (void)dmaRegs[2];

    for (retry = 0; retry <= 9; retry++) {
        copyToSram(buffer, (void *)dest, 0x10);
        verifyResult = executeCompareFromStack(buffer, (void *)dest, 0x10);
        if (verifyResult == 0) break;
    }

    if (verifyResult != 0) {
        *(u32 *)(buffer + 0x10) = 0;
        D_040000D4[0] = (u32)(buffer + 0x10);
        D_040000D4[1] = (u32)buffer;
        D_040000D4[2] = DMA_FILL_CTRL;
        (void)D_040000D4[2];
        copyToSram(buffer, (void *)dest, 0x10);
    }
}
