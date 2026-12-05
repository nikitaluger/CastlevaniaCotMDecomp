
extern u8 gMainWorkspace[];
extern u8 *D_0866F840[];

struct CrossfadeGfxState {
    u16 pad0;
    u16 pad2;
    u16 f4;
    u16 f6;
    u16 f8;
};
extern struct CrossfadeGfxState gCrossfadeGfxState;

void initCrossfadeGfxState(void)
{
    u8 *ws = gMainWorkspace;
    u8 *p = ws + 0x50;
    u8 *ptr;
    if (*p != 0x0F) {
        u8 *tbl = (u8 *)D_0866F840;
        ptr = *(u8 **)(tbl + *p * 4) + (u32)(*(ws + 0x51)) * 0x60;
    } else {
        ptr = D_0866F840[*p];
    }

    gCrossfadeGfxState.f4 = *(u16 *)(ptr + 0x5A);
    gCrossfadeGfxState.f6 = 0x0808;
    gCrossfadeGfxState.f8 = 0;
}
