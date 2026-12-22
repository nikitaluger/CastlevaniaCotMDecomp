extern u8 D_020278D0[];
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E0(void *, s32);
struct SR3D070 { u8 _0[4]; u16 f4; u16 f6; };

/**
 * Updates screen crossfade blend registers from the menu fade timer: while the timer is nonzero it
 * decrements it and sets BLDALPHA/BLDCNT for the fade level, and when it reaches zero it clears
 * blending and advances the entity script to the next command.
 */
void updateScreenFadeStep(void *entity) {
    u8 *self = entity;
    struct SR3D070 *blendRegs = (struct SR3D070 *)0x03000830;
    u32 zero = 0;
    u8 *scriptPtr;
    u8 *fadeTimerPtr;
    u8 *menuState;
    s32 *callbackTable;
    s32 fadeTimer;
    u8 fadeTimerVal; u8 command; u32 scriptBase;
    blendRegs->f4 = 0x3F53;
    menuState = D_020278D0;
    fadeTimerPtr = menuState + 0x67;
    fadeTimer = *(s8 *)fadeTimerPtr;
    blendRegs->f6 = fadeTimer | ((16 - fadeTimer) << 8);
    fadeTimerVal = *fadeTimerPtr;
    if (*(s8 *)fadeTimerPtr == 0) {
        blendRegs->f4 = 0;
        *(u8 *)((u8 *)((( *(s16 *)(self + 0x22)) << 1) + (s32)self + 0x19)) = zero;
        callbackTable = (s32 *)0x08671BB0;
        scriptPtr = self + 0x18;
        invokeScriptStep(scriptPtr, self + 0x22, *callbackTable);
        *(u8 *)((u8 *)((( *(s16 *)(self + 0x22)) << 1) + (s32)self + 0x19)) += 1;
        scriptPtr += *(s16 *)(self + 0x22) << 1;
        command = *scriptPtr;
        scriptBase = *(u32 *)(self + 0x14);
        sub_080C31E0(self, *(s32 *)((command << 2) + scriptBase));
    } else {
        *fadeTimerPtr = fadeTimerVal - 2;
        if ((s8)(fadeTimerVal - 2) < 0) *fadeTimerPtr = zero;
    }
}
