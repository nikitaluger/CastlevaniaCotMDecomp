extern void updateObjectTree(void *);
extern void sub_08016A00(void);
extern void sub_08016A14(void);
extern void sub_0801668C(void);
extern void sub_080112FC(void);
extern void sub_08016324(void);
extern void sub_080166A8(void);
extern void sub_0808C238(void);
extern void _call_via_r3(void *, void *, s32, s32);
extern u8 gMainWorkspace[];
extern u8 gCrossfadeGfxState[];
extern u32 gScriptStepCallbacks[];

void sub_08006F78(void *arg0)
{
    u8 *__base_gCrossfadeGfxState;
    u8 *ws = (u8 *)gMainWorkspace;
    u8 *hw = (u8 *)0x02025358;
    u32 *flags = (u32 *)(ws + 0x1848);
    u32 v;

    if (!(flags[0] & 0x40000000)) {
        updateObjectTree(*(void **)(ws + 0x184C));
        (*(u32 *)(ws + 0x188C))++;
    }
    if (!(flags[0] & 0x20000000)) {
        updateObjectTree(*(void **)(ws + 0x1850));
    }
    if (!(flags[0] & 0x10000000)) {
        updateObjectTree(*(void **)(ws + 0x1854));
    }
    if (!(flags[0] & 0x08000000)) {
        updateObjectTree(*(void **)(ws + 0x1858));
    }
    if (!(flags[0] & 0x04000000)) {
        do { sub_08016A00();
        updateObjectTree(*(void **)(ws + 0x185C));
        sub_08016A14();
        v = *(u32 *)(hw + 0xA0); } while (0);
        *(u32 *)(hw + 0xA0) = (v == 0x7FFFFFFF) ? v : v + 1;
    }
    if (!(flags[0] & 0x02000000)) {
        updateObjectTree(*(void **)(ws + 0x1860));
        (*(u32 *)(ws + 0x1894))++;
    }
    if (!(flags[0] & 0x01000000)) {
        updateObjectTree(*(void **)(ws + 0x1864));
        sub_0801668C();
    }
    if (!(flags[0] & 0x00800000)) {
        updateObjectTree(*(void **)(ws + 0x1868));
        (*(u32 *)(ws + 0x1898))++;
    }
    if (!(flags[0] & 0x00400000)) {
        updateObjectTree(*(void **)(ws + 0x186C));
        (*(u32 *)(ws + 0x1890))++;
        sub_080112FC();
    }
    if (!(flags[0] & 0x00200000)) {
        updateObjectTree(*(void **)(ws + 0x1870));
        (*(u32 *)(ws + 0x189C))++;
    }
    if (!(flags[0] & 0x00100000)) {
        updateObjectTree(*(void **)(ws + 0x1874));
    }
    if (!(flags[0] & 0x00080000)) {
        updateObjectTree(*(void **)(ws + 0x1878));
    }
    if (!(flags[0] & 0x00040000)) {
        updateObjectTree(*(void **)(ws + 0x187C));
    }
    if (!(flags[0] & 0x00020000)) {
        updateObjectTree(*(void **)(ws + 0x1880));
        (*(u32 *)(ws + 0x18A0))++;
        updateObjectTree(*(void **)(ws + 0x1888));
        sub_08016324();
        sub_080166A8();
        v = *(u32 *)(ws + 0x14B4) & 0xFF00;
        if (v == 0x100 || v == 0x400 || v == 0x800) {
            __base_gCrossfadeGfxState = gCrossfadeGfxState;
            if (*(u32 *)(ws + 0x14C0) & 1)
                *(u16 *)(__base_gCrossfadeGfxState + 4) = 0xBF;
            else
                *(u16 *)(__base_gCrossfadeGfxState + 4) = 0xFF;
        }
    }
    do { if (arg0 != 0) {
        u8 *self = (u8 *)arg0;
        s32 zero = 0;
        sub_0808C18C();
        *(u8 *)(self + (*(s16 *)(self + 0x22) * 2) + 0x19) = zero;
        _call_via_r3(self + 0x18, self + 0x22, 6, gScriptStepCallbacks[0]);
    } else {
        *(u16 *)(__base_gCrossfadeGfxState + 4) = 0;
    } } while (0);
}
