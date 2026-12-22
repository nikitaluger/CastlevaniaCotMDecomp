extern u8 gGameStatus[];
void readSaveSlot(u8);
u8 calcSaveChecksum(u8 *);

/* Load save slot `slot` into the save buffer and report whether it is valid:
 * non-empty and its stored checksum byte (block[9]) matches the computed one. */
s32 isSaveSlotValid(u8 slot) {
    u8 *saveBlock = gGameStatus;
    readSaveSlot(slot);
    if (*saveBlock != 0) {
        u8 checksum = calcSaveChecksum(saveBlock);
        if (checksum == saveBlock[9]) return 1;
    }
    return 0;
}
