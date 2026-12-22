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

/* Ends a script wait step: when the timer flag is set it updates the timer's
 * frame and clears the wait field, forwards a pending script value or mode,
 * runs any cleanup callback, then clears the step byte and invokes the next
 * script handler. */
void completeScriptWaitStep(void *self) {
    u8 *scriptState = *(u8 **)((u8 *)self + 0x3C);
    u8 *timer;
    s32 timeValue;
    void *callbackTable;

    if ((*(u8 *)(scriptState + 0x1C) & 2) == 0) return;
    timer = *(u8 **)(scriptState + 4);
    timeValue = *(s32 *)(scriptState + 0x10);
    if (timeValue < 0) timeValue += 0xFFFF;
    {
        s32 frameIndex = (timeValue >> 16) - 31;
        u32 zeroValue = 0;
        *(u16 *)(timer + 6) = (u16)frameIndex;
        *(u16 *)(scriptState + 0x14) = zeroValue;
    }
    {
        u8 *scriptPtr = *(u8 **)(scriptState + 0x18);
        s32 scriptValue = *(s32 *)(scriptPtr + 4);
        if (scriptValue != 0) {
            gMainWorkspace.scriptValue = scriptValue;
        } else if (*(u16 *)scriptPtr == 0x1000) {
            gMainWorkspace.mode = 1;
        }
    }
    {
        u8 *scriptPtr = *(u8 **)(scriptState + 0x18);
        if (*(u32 *)(scriptPtr + 8) != 0) D_0808D0A4(*(void **)(scriptPtr + 8));
    }
    *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = 0;
    callbackTable = &gScriptStepCallbacks;
    sub_080C31E8((u8 *)self + 0x18, (u8 *)self + 0x22, 1, *(void **)callbackTable);
}
