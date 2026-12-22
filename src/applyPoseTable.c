extern void copyPoseAttrs(s32, void *);
extern u8 gPoseRecordTable[];

/* Chooses one of three pose tables from the source's state, then copies the
 * table's six 8-byte records into the owner and its five linked slots. */
/**
 * Picks a pose set from the source object's state and substate (0, 1 or 2) and copies that set's six
 * 8-byte pose records: the first into the owner object and the remaining five into the linked slots. A
 * default/unknown state leaves the set at 1.
 */
void applyPoseTable(u8 *source, u8 *owner, s32 *slots) {
    s32 *slotList = slots;
    s32 poseSet = 1;
    u8 sourceState = *(u8 *)(source + 0x24);
    u8 *record;
    s32 *slot;
    u32 i;
    s32 tableOffset;
    s32 ownerPose;

    switch (sourceState) {
    case 2: case 3: case 4: case 5: case 6:
        if (*(u8 *)(source + 0x25) == 0) goto set2;
        if (*(u8 *)(source + 0x25) == 2) goto set0;
        goto end;
    case 1:
        if (*(u8 *)(source + 0x25) == 0) goto set2;
        if (*(u8 *)(source + 0x25) != 2) goto end;
        goto set0;
    default: goto end;
    }
set2:
    poseSet = 2;
    goto end;
set0:
    poseSet = 0;
end:
    ownerPose = *(s32 *)(owner + 0x28);
    tableOffset = poseSet * 0x30;
    copyPoseAttrs(ownerPose, gPoseRecordTable + tableOffset);
    i = 0;
    record = gPoseRecordTable + tableOffset + 8;
    slot = slotList;
    for (; i <= 4; i++) {
        copyPoseAttrs(*slot++, record);
        record += 8;
    }
}
