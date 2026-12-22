extern u8 gGameStatus[];
extern u8 D_02025FF0[];
static inline void dma_pair_c18c(volatile s32 *dma, s32 *src) {
    dma[0] = (s32)src;
    dma[1] = 0x050001E0;
    dma[2] = 0x80000010;
    (void)dma[2];
    dma[0] = (s32)src;
    dma[1] = 0x050002C0;
    dma[2] = 0x80000010;
    (void)dma[2];
}
/**
 * Updates palette DMA transfers for specific menu states by selecting one of two source tables
 * depending on game status.
 */
void updatePaletteDmaForMenuState(void) {
    u8 *gameStatus; u8 *mainWork; u32 menuSelection;
    gameStatus = gGameStatus; mainWork = D_02025FF0;
    menuSelection = ((*(u8 *)(mainWork + 0x50)) << 8) + *(u8 *)(mainWork + 0x51);
    switch (menuSelection - 0xA01) {
    case 0: case 2: case 4: case 5: case 8: case 9: case 10:
        if (gameStatus[0x3CF] == 3) dma_pair_c18c((volatile s32 *)0x040000D4, (s32 *)0x085D3CC4);
        else dma_pair_c18c((volatile s32 *)0x040000D4, (s32 *)0x085D3D24);
        break;
    default: break;
    }
}
