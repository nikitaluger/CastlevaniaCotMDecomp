struct GameState_931C8 {
    u8 _0[0x10];
    u32 scriptValue;
    u8 _14[0x28];
    u16 mode;
};
extern struct GameState_931C8 gMainWorkspace;
extern void sub_080C31E8(void *, void *, s32, void *);
extern void D_0808D0A4(void *);
extern void *gScriptStepCallbacks;

void sub_080931C8(void *self) {
    u8 *work = *(u8 **)((u8 *)self + 0x3C);
    u8 *timerBase;
    s32 v;
    void *fn;

    if ((*(u8 *)(work + 0x1C) & 2) == 0) return;
    timerBase = *(u8 **)(work + 4);
    v = *(s32 *)(work + 0x10);
    if (v < 0) v += 0xFFFF;
    {
        s32 frame = (v >> 16) - 31;
        u32 zero = 0;
        *(u16 *)(timerBase + 6) = (u16)frame;
        *(u16 *)(work + 0x14) = zero;
    }
    {
        u8 *p = *(u8 **)(work + 0x18);
        s32 scriptValue = *(s32 *)(p + 4);
        if (scriptValue != 0) {
            gMainWorkspace.scriptValue = scriptValue;
        } else if (*(u16 *)p == 0x1000) {
            gMainWorkspace.mode = 1;
        }
    }
    {
        u8 *p = *(u8 **)(work + 0x18);
        if (*(u32 *)(p + 8) != 0) D_0808D0A4(*(void **)(p + 8));
    }
    *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = 0;
    fn = &gScriptStepCallbacks;
    sub_080C31E8((u8 *)self + 0x18, (u8 *)self + 0x22, 1, *(void **)fn);
}
