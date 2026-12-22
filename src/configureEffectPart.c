extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern u8 gPartDefinitions[];

s16 scalePercentSaturate16(u16, u16);

/* Configure one display-part slot of an effect: copy the 12-byte part
 * definition (width, height, x, y, damage percent, lifetime) selected for the
 * given sprite frame, scale its damage by the global base value, and set the
 * part's flags from bit 0 of the global state byte. */
/**
 * Configures one display-part slot of an effect: copies the 12-byte part definition (width, height, x,
 * y, damage, lifetime) selected for the given sprite frame into the part object, scales its damage by
 * the global base value, and sets the part's flags from bit 0 of the global state byte.
 */
void configureEffectPart(void *entity, s16 frameId, s16 slotIndex)
{
    u8 *gameStatus = gGameStatus;
    u16 *partDef = (u16 *)(gPartDefinitions + (s32)frameId * 12);
    s32 slotOffset = (s32)slotIndex * 4;
    u8 *partSlotPtr = (u8 *)entity;
    u8 **partSlot;
    u8 *mainWorkspace;
    u8 *part;

    partSlotPtr += 0x2C;
    partSlotPtr += slotOffset;
    partSlot = (u8 **)partSlotPtr;

    *(u16 *)(*((u8 * volatile *)partSlot) + 6) = partDef[0];
    *(u16 *)(*((u8 * volatile *)partSlot) + 8) = partDef[1];
    *(u16 *)(*((u8 * volatile *)partSlot) + 10) = partDef[2];
    *(u16 *)(*((u8 * volatile *)partSlot) + 12) = partDef[3];
    *(u16 *)(*((u8 * volatile *)partSlot) + 14) = scalePercentSaturate16(*(u16 *)(gameStatus + 0x2E2), partDef[4]);

    part = *((u8 * volatile *)partSlot);
    mainWorkspace = gMainWorkspace;
    *(u8 *)(part + 1) = *(u8 *)(mainWorkspace + 0x1510) & 1;
    *(u16 *)(*((u8 * volatile *)partSlot) + 24) = partDef[5];
}
