extern s32 isGameStatusFlagSet(u16);
extern void spawnTilemapEffect(void *, s32, s32, u16);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void sub_080C31E0(void *, void *);

extern s32 gScriptEventCallbackTable;
extern u8 gScriptOpcodeHandlerTable;
extern u8 gTilemapPages[];
extern u8 gMainWorkspace[];

/* Run one script step of a script thread: spawn its tilemap effects once when
 * allowed, tick the step timer, then dispatch the step's opcode handler. */
void updateScriptStep(void *thread) {
    u16 *attrPtr;
    void *work;
    s32 cleared;

    attrPtr = *(u16 **)((u8 *)thread + 0xAC);
    work = *(void **)((u8 *)thread + 0x3C);

    if (*(u8 *)((u8 *)thread + *(s16 *)((u8 *)thread + 0x22) * 2 + 0x1A) != 1) {
        if (isGameStatusFlagSet(*(u16 *)((u8 *)*(void **)((u8 *)work + 0x08) + 4)) != 0) {
            u32 oldAttr;
            u32 newAttr;
            oldAttr = *attrPtr;
            newAttr = 4;
            cleared = 0;
            newAttr |= oldAttr;
            *attrPtr = (u16)newAttr;

            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         (*(s32 *)work + (s32)0xFFF00000) >> 0x15,
                         *(s32 *)((u8 *)work + 4) >> 0x15,
                         *(u16 *)((u8 *)*(void **)((u8 *)work + 0x08) + 0));

            spawnTilemapEffect(gTilemapPages + (gMainWorkspace[0x18A8] << 6),
                         (*(s32 *)work + 0x100000) >> 0x15,
                         *(s32 *)((u8 *)work + 4) >> 0x15,
                         *(u16 *)((u8 *)*(void **)((u8 *)work + 0x08) + 2));

            *(u8 *)((u8 *)thread + *(s16 *)((u8 *)thread + 0x22) * 2 + 0x1B) = (u8)cleared;
            {
                s32 *callbackPtr = &gScriptEventCallbackTable;
                sub_080C31E8((u8 *)thread + 0x18, (u8 *)thread + 0x22, 1, *callbackPtr);
            }
        }
    }

    *(void **)((u8 *)thread + 0x14) = (void *)&gScriptOpcodeHandlerTable;
    *(s16 *)((u8 *)thread + 0x22) += 1;

    {
        s16 step = *(s16 *)((u8 *)thread + 0x22);
        *(u8 *)((u8 *)thread + step * 2 + 0x19) += 1;
    }

    {
        s16 step = *(s16 *)((u8 *)thread + 0x22);
        s32 stepOff;
        u8 *script;
        u8 opcode;
        stepOff = step * 2;
        script = (u8 *)thread + 0x18;
        script = script + stepOff;
        opcode = *script;
        sub_080C31E0(thread, *(void **)(*(u8 **)((u8 *)thread + 0x14) + opcode * 4));
    }

    *(s16 *)((u8 *)thread + 0x22) -= 1;
}
