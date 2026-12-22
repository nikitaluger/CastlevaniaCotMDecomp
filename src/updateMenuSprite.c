extern u8 gMenuState[];

/**
 * Updates a menu sprite: sets its attribute flags, chooses its OAM data from the current menu
 * selection, and positions it from the menu state and the sprite's case index.
 */
void updateMenuSprite(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *spriteFlags = sprite + 0x2A;
    u8 newFlags;
    s8 caseIndex;

    newFlags = 0x40 | *spriteFlags;
    *spriteFlags = newFlags;

    {
        u8 menuValue = gMenuState[0xF8];
        u8 rawIndex = *(u8 *)(self + 0x44);
        s32 signedIndex = (s32)rawIndex << 24;
        signedIndex = signedIndex >> 16;
        signedIndex = signedIndex >> 8;
        if ((s32)menuValue == signedIndex) {
            *(u32 *)(sprite + 0x24) = 0x08642884;
        } else {
            *(u32 *)(sprite + 0x24) = 0x08642894;
        }
    }

    caseIndex = *(s8 *)(self + 0x44);
    if (caseIndex == 0) goto case0;
    if (caseIndex == 1) goto case1;
    goto end;

case0:
    *(u32 *)(sprite + 0x14) = (gMenuState[0x41] << 0x14) + (0xC0 << 0xE);
    *(u32 *)(sprite + 0x18) = 0xFFF80000;
    goto end;

case1:
    *(u32 *)(sprite + 0x14) = (gMenuState[0x40] << 0x14) + (0xC0 << 0xE);
    *(u32 *)(sprite + 0x18) = (0x80 << 0xE);

end:
    return;
}
