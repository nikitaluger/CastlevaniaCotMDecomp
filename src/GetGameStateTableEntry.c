extern u8 gGameStatus[];
extern u8 D_08100470[];
extern u8 D_08100480[];
extern u8 D_08100490[];
extern u8 D_081004A0[];
extern u8 D_081004C0[];
extern u8 D_081004C8[];
extern u8 D_081004E8[];
extern u8 D_081004F8[];
extern u8 D_08100518[];
extern u8 D_08100540[];
extern u8 D_08100550[];
extern u8 D_08100570[];
extern u8 D_08100578[];
extern u8 D_081005A0[];
struct Inner90F70 { u8 pad[4]; u8 * volatile f4; };
/**
 * Selects one of several data tables by game status index and returns an 8-byte entry pointer scaled
 * from an offset in the object's data.
 */
void *GetGameStateTableEntry(void *obj) {
    u8 *gameStatus = gGameStatus;
    struct Inner90F70 *dataInfo = *(struct Inner90F70 **)((u8 *)obj + 0xAC);
    u8 tableSetIndex = gameStatus[0x94];
    void *entryPtr;
    switch (tableSetIndex) {
    case 0: entryPtr = D_08100470 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 1: entryPtr = D_08100480 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 2: entryPtr = D_08100490 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 3: entryPtr = D_081004A0 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 4: entryPtr = D_081004C0 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 5: entryPtr = D_081004C8 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 6: entryPtr = D_081004E8 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 7: entryPtr = D_081004F8 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 8: entryPtr = D_08100518 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 9: entryPtr = D_08100540 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 10: entryPtr = D_08100550 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 11: entryPtr = D_08100570 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 12: entryPtr = D_08100578 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    case 13: entryPtr = D_081005A0 + (*(u16 *)(((struct Inner90F70 *)dataInfo)->f4 + 6) << 3); break;
    }
    return entryPtr;
}
