extern void scanSaveSlotFlags(void *, void *);
extern void playSoundAndLoadTiles(u16, u16, s32);
extern void redrawMenuEntry(s32, s32, void *);
extern void sub_0800BDBC(void *, void *, u32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u16 gCameraState[];
extern u16 gMenuSoundTable[];

/* Updates a save/menu object: scan save-slot validity, dispatch the command byte
 * in the object's data to play a sound, load tiles and draw the matching screen,
 * then advance and run the object's timer callbacks. */
void updateSaveMenuActor(void *arg0) {
    u8 *bytes = (u8 *)arg0;
    u8 *menuData = *(u8 **)(bytes + 0x3C);
    u8 *timerEntry;
    u8 command;
    s32 *callbacks;

    scanSaveSlotFlags(bytes, menuData);
    *(u8 *)(bytes + 0x54) = 0xFF;
    command = *(u8 *)(menuData + 0x635);
    switch (command) {
    case 0: {
        u16 *soundTable = gMenuSoundTable;
        u32 offset = 0x636;
        playSoundAndLoadTiles(soundTable[*(u8 *)(menuData + offset)], 0x9C << 2, offset - 0x36);
        *(u8 *)(bytes + 0x50) = 0;
        break;
    }
    case 1:
        playSoundAndLoadTiles(0x81D4, 0x9C << 2, 0x600);
        redrawMenuEntry(*(s8 *)(bytes + 0x50), 0, menuData);
        break;
    case 3: {
        u32 offset = 0x638;
        if (*(u8 *)(menuData + offset) != 0)
            playSoundAndLoadTiles(0x81D5, 0x9C << 2, offset - 0x38);
        else
            playSoundAndLoadTiles(0x81DD, 0x9C << 2, offset - 0x38);
        redrawMenuEntry(*(s8 *)(bytes + 0x50), 0, menuData);
        break;
    }
    case 2:
    case 4:
        sub_0800BDBC(menuData + 0x600, menuData, 0x06004A20 + ((gCameraState[0x951] & 0xC) << 12));
        break;
    case 5:
        if (*(u8 *)(menuData + 0x638) != 0)
            playSoundAndLoadTiles(0x81D6, 0x9C << 2, 0x600);
        else
            playSoundAndLoadTiles(0x81DD, 0x9C << 2, 0x600);
        redrawMenuEntry(*(s8 *)(bytes + 0x50), 1, menuData);
        redrawMenuEntry(*(s8 *)(bytes + 0x54), 2, menuData);
        break;
    case 6:
        if (*(u8 *)(menuData + 0x638) != 0)
            playSoundAndLoadTiles(0x81DA, 0x9C << 2, 0x600);
        else
            playSoundAndLoadTiles(0x81DD, 0x9C << 2, 0x600);
        redrawMenuEntry(*(s8 *)(bytes + 0x50), 0, menuData);
        break;
    }
    *(u8 *)(bytes + *(s16 *)(bytes + 0x22) * 2 + 0x19) = 0;
    callbacks = (s32 *)0x08671BB0;
    timerEntry = bytes + 0x18;
    invokeScriptStep(timerEntry, bytes + 0x22, *callbacks);
    (*(u8 *)(bytes + *(s16 *)(bytes + 0x22) * 2 + 0x19))++;
    timerEntry += *(s16 *)(bytes + 0x22) * 2;
    sub_080C31E0(bytes, *(s32 *)((u8 *)*(void **)(bytes + 0x14) + *timerEntry * 4));
}
