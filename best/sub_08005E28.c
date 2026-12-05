
extern void sub_080C31E4(void *, void *, s32);
extern u8 D_080C98AF[];
extern u32 gScriptCmdCallbackTable[];
extern struct S_03000830 { u8 pad[8]; u16 field8; } gCrossfadeGfxState;

void sub_08005E28(u8 *arg0)
{
    u8 *p;
    u8 v;

    p = arg0 + *(s16 *)(arg0 + 0x22) * 2;
    v = p[0x19];
    if (v == 0x10) {
        gCrossfadeGfxState.field8 = v;
        p = arg0 + *(s16 *)(arg0 + 0x22) * 2;
        p[0x19] = 0;
        sub_080C31E4(arg0 + 0x18, arg0 + 0x22, gScriptCmdCallbackTable[0]);
    } else {
        gCrossfadeGfxState.field8 = D_080C98AF[v - 1];
    }
}
