void sub_08061F88(s32);
void invokeScriptStep(void *, void *, s32);

/* Loads tile graphics into VRAM (0x06016000) and two 64-byte palettes into
 * palette RAM (0x05000380/0x050003A0) with three DMA copies, services pending
 * VBlank work, clears a byte flag in the object, then calls the callback held
 * in the pointer table at 0x08671BB0 with (obj+0x18, obj+0x22). */
/**
 * Script command: loads a block of tile graphics into VRAM and two 64-byte palettes into palette RAM
 * with three DMA copies, services the HUD/message window, clears the current script step byte and
 * advances the script callback.
 */
void scriptCmdLoadMessageGraphics(void *entity) {
    u8 *scriptObj = entity;
    vu32 *dmaRegs = (vu32 *)0x040000D4;
    s32 dmaControl;
    dmaRegs[0] = 0x084548A4;
    dmaRegs[1] = 0x06016000;
    dmaRegs[2] = 0x80000DE0;
    dmaControl = dmaRegs[2];
    dmaRegs[0] = 0x08453F20;
    dmaRegs[1] = 0x05000380;
    dmaRegs[2] = 0x80000010;
    dmaControl = dmaRegs[2];
    dmaRegs[0] = 0x08453F40;
    dmaRegs[1] = 0x050003A0;
    dmaRegs[2] = 0x80000010;
    dmaControl = dmaRegs[2];
    sub_08061F88(dmaControl);
    *(u8 *)(scriptObj + *(s16 *)(scriptObj + 0x22) * 2 + 0x19) = 0;
    {
        void **callbackTable;
        callbackTable = (void **)0x08671BB0;
        invokeScriptStep(scriptObj + 0x18, scriptObj + 0x22, *callbackTable);
    }
}
