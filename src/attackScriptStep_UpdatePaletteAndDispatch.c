void uploadObjPaletteBlock(s32, void *, s32, s32);
void sub_080B08C8(void);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

/* Attack-step script callback: write two global parameters, destroy two child
 * objects, clear that entity type from the global list, load a palette via DMA,
 * then clear the script byte and dispatch the next handler. */
/**
 * Attack-step script callback: programs the palette-fade registers, invokes the callbacks of the two
 * child objects, destroys any remaining effect children, uploads a palette block, then clears the
 * script byte and dispatches the next handler.
 */
void attackScriptStep_UpdatePaletteAndDispatch(u8 *self) {
    u8 *scriptState = (u8 *)*(u32 *)(self + 0x3C);
    u8 *aimCtrl = scriptState + 0x48;
    u8 *gfxState = (u8 *)0x03000830;
    s32 zero = 0;
    u16 blendValue = 0xFD << 6;
    u8 fadeLevel;
    u8 *child;
    void *paletteSrc;
    s32 *callbackTable;

    *(u16 *)(gfxState + 4) = blendValue;
    fadeLevel = *(u8 *)(scriptState + 0x95);
    *(u16 *)(gfxState + 6) = fadeLevel | ((0x10 - fadeLevel) << 8);
    child = *(u8 **)(scriptState + 0x48);
    sub_080C31E0(child, *(void **)(child + 0x24));
    child = *(u8 **)(aimCtrl + 4);
    sub_080C31E0(child, *(void **)(child + 0x24));
    sub_080B08C8();
    paletteSrc = (void *)0x083F4B1C;
    uploadObjPaletteBlock(1, paletteSrc, 0, 1);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x17) = zero;
    callbackTable = (s32 *)0x08671BB4;
    invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
}
