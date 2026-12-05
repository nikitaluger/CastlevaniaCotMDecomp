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
void *sub_08090F70(void *arg0) {
    u8 *gs = gGameStatus;
    struct Inner90F70 *r2 = *(struct Inner90F70 **)((u8 *)arg0 + 0xAC);
    u8 idx = gs[0x94];
    void *result;
    switch (idx) {
    case 0: result = D_08100470 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 1: result = D_08100480 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 2: result = D_08100490 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 3: result = D_081004A0 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 4: result = D_081004C0 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 5: result = D_081004C8 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 6: result = D_081004E8 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 7: result = D_081004F8 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 8: result = D_08100518 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 9: result = D_08100540 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 10: result = D_08100550 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 11: result = D_08100570 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 12: result = D_08100578 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    case 13: result = D_081005A0 + (*(u16 *)(((struct Inner90F70 *)r2)->f4 + 6) << 3); break;
    }
    return result;
}
