extern void updateObjectTree(void *);
extern void sub_08016A00(void);
extern void sub_08016A14(void);
extern void sub_0801668C(void);
extern void sub_080112FC(void);
extern void updateSpriteListOffsets(void);
extern void sub_080166A8(void);
extern void sub_0808C238(void);
extern void _call_via_r3(void *, void *, s32, s32);
extern u8 gMainWorkspace[];
extern u8 gCrossfadeGfxState[];
extern u32 gScriptStepCallbacks[];

void sub_08006F78(void *arg0)
{
    u8 *ws = (u8 *)gMainWorkspace;
    u8 *self = (u8 *)arg0;
    
    u8 *hw = (u8 *)0x02025358;
    int debug = 0;
    u32 *flags = (u32 *)(ws + 0x1848);
    u32 v;
    u32 temp;

    temp = flags[0] & 0x40000000;
    if (!temp) {
        do { do { updateObjectTree(*(void **)(ws + 0x184C)); } while (0); } while (0);
        (*(u32 *)(ws + 0x188C))++;
    }
    if (!(flags[0] & 0x20000000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1850)); } while (0); } while (0); } while (0);
    }
    if (!(flags[0] & 0x10000000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1854)); } while (0); } while (0); } while (0);
    }
    if (!(flags[0] & 0x08000000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1858)); } while (0); } while (0); } while (0);
    }
    if (!(flags[0] & 0x04000000)) {
        __repair_rows: { sub_08016A00();
        do { do { do { updateObjectTree(*(void **)(ws + 0x185C)); } while (0); } while (0); } while (0);
        sub_08016A14();
        do { v = *(u32 *)(hw + 0xA0); } while (0); }
if (0) goto __repair_rows;
        *(u32 *)(hw + 0xA0) = (v == 0x7FFFFFFF) ? v : v + 1;
    }
    if (!(flags[0] & 0x02000000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1860)); } while (0); } while (0); } while (0);
        (*(u32 *)(ws + 0x1894))++;
    }
    if (!(flags[0] & 0x01000000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1864)); } while (0); } while (0); } while (0);
        sub_0801668C();
    }
    if (!(flags[0] & 0x00800000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1868)); } while (0); } while (0); } while (0);
        (*(u32 *)(ws + 0x1898))++;
    }
    if (!(flags[0] & 0x00400000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x186C)); } while (0); } while (0); } while (0);
        (*(u32 *)(ws + 0x1890))++;
        sub_080112FC();
    }
    if (!(flags[0] & 0x00200000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1870)); } while (0); } while (0); } while (0);
        (*(u32 *)(ws + 0x189C))++;
    }
    if (!(flags[0] & 0x00100000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1874)); } while (0); } while (0); } while (0);
    }
    if (!(flags[0] & 0x00080000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1878)); } while (0); } while (0); } while (0);
    }
    if (!(flags[0] & 0x00040000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x187C)); } while (0); } while (0); } while (0);
    }
    if (!(flags[0] & 0x00020000)) {
        do { do { do { updateObjectTree(*(void **)(ws + 0x1880)); } while (0); } while (0); } while (0);
        (*(u32 *)(ws + 0x18A0))++;
        do { do { do { updateObjectTree(*(void **)(ws + 0x1888)); } while (0); } while (0); } while (0);
        updateSpriteListOffsets();
        sub_080166A8();
        do { v = *(u32 *)(ws + 0x14B4) & 0xFF00; } while (0);
        if (v == 0x100 || v == 0x400 || v == 0x800) {
u8 *__base_gCrossfadeGfxState;

            __base_gCrossfadeGfxState = gCrossfadeGfxState;
            if (*(u32 *)(ws + 0x14C0) & 1)
                *(u16 *)(__base_gCrossfadeGfxState + 4) = 0xBF;
            else
                *(u16 *)(__base_gCrossfadeGfxState + 4) = 0xFF;
            sub_0808C18C();
            *(u8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = 0;
            do { _call_via_r3(self + 0x18, self + 0x22, 6, gScriptStepCallbacks[0]); } while (0);
        }
    }
    if (v == 0x200) {
        u8 *gfx = (u8 *)gCrossfadeGfxState;
        u8 *cam = (u8 *)0x02021E90;
        *(u16 *)(gfx + 4) = 0x1542;
        *(u16 *)(gfx + 8) = 0x1010;
        *(u32 *)(cam + 0x12BC) = 0;
        *(u16 *)(cam + 0x12A0) &= 0xBFFF;
        *(u32 *)(ws + 0x14A8) = 0;
        *(u8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = 0;
        _call_via_r3(self + 0x18, self + 0x22, 10, gScriptStepCallbacks[0]);
    }
    if (v != 0x200 && v != 0x100 && v != 0x400 && v != 0x800 &&
        *(u32 *)(ws + 0x186C) == 0)
        sub_0808C238();
    for (;;)
    {
    {
 if (arg0 != 0) {
        s32 zero = 0;
        sub_0808C18C();
        *(u8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = zero;
        _call_via_r3(self + 0x18, self + 0x22, 9, gScriptStepCallbacks[0]);
    } else {
u8 *__base_gCrossfadeGfxState;

        __base_gCrossfadeGfxState = gCrossfadeGfxState;
        *(u16 *)(__base_gCrossfadeGfxState + 4) = 0;
    }
    }
    if (debug)
    {
        continue;
    }
    break;
    }
}
