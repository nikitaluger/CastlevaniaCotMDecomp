extern u8 gGameStatus[];
extern u8 D_02025FF0[];

static inline void dma_pair_c238(volatile s32 *dma, s32 *src)
{
    dma[0] = (s32)src;
    dma[1] = 0x050001E0;
    dma[2] = 0x80000010;
    (void)dma[2];
    dma[0] = (s32)src;
    dma[1] = 0x050002C0;
    dma[2] = 0x80000010;
    (void)dma[2];
}

void sub_0808C238(void)
{
    u8 *gs;
    u8 *B;
    u32 sel;

    gs = gGameStatus;
    B = D_02025FF0;
    sel = ((*(u8 *)(B + 0x50)) << 8) + *(u8 *)(B + 0x51);
    switch (sel - 0xA01) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
        if (gs[0x3CF] == 3)
            dma_pair_c238((volatile s32 *)0x040000D4, (s32 *)0x085D3D04);
        else
            dma_pair_c238((volatile s32 *)0x040000D4, (s32 *)0x085D3CE4);
        break;
    default:
        break;
    }
}
