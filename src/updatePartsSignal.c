extern u32 nextRandomWord(void);
extern void setPartsOneShotSignalFlag(void *);
extern void setSpriteFacingToTarget(void *, s32);
extern void startScriptStep(void *, void *, s32);
extern s32 objectWithinFocusRadius(void *, s32);
extern u32 gScriptCmdCallbackTable;
extern u8 gMainWorkspace[];

typedef struct {
    u8 pad[0x3C];
    u16 field;
} MainWs;

/* Randomly sets a parts one-shot signal and updates movement direction. */ void updatePartsSignal(u8 *scriptThread)
{
    u8 *sprite;
    u8 *stepState;
    u8 *work;
    s32 savedKind;
    s32 stepIndex;
    s32 ret;

    sprite = *(u8 **)(scriptThread + 0x38);
    work = *(u8 **)(scriptThread + 0x3C);
    do { stepState = work + 0x48; } while (0);
    if ((nextRandomWord() & 0xFF) == 0)
        setPartsOneShotSignalFlag(*(void **)(stepState + 0x14));
    setSpriteFacingToTarget(sprite, *(s32 *)(work + 8));
    savedKind = stepState[0x1C];
    if (savedKind != 0)
    {
        stepIndex = *(s16 *)(scriptThread + 0x22);
        if (((u8 *)((u32)(stepIndex * 2) + (u32)scriptThread))[0x19] == 0x1E)
        {
            *(u32 *)(work + 0x10) = (0x10 & *(u16 *)(sprite + 2)) ? (0x80 << 8) : 0xFFFF8000;
            stepIndex = *(s16 *)(scriptThread + 0x22);
            ((u8 *)((u32)(stepIndex * 2) + (u32)scriptThread))[0x19] = 0;
            { const u32 *p = &gScriptCmdCallbackTable; startScriptStep(scriptThread + 0x18, scriptThread + 0x22, *p); }
        }
    }
    else
    {
        if (((MainWs *)gMainWorkspace)->field != 0)
        {
            ret = objectWithinFocusRadius(work, 0xE0 << 15);
            if (ret != 0 || (*(u16 *)(work + 0) & 2) != 0)
            {
                stepState[0x1C] = 1;
                *(u32 *)(work + 0x10) = (0x10 & *(u16 *)(sprite + 2)) ? (0x80 << 8) : 0xFFFF8000;
                stepIndex = *(s16 *)(scriptThread + 0x22);
                ((u8 *)((u32)(stepIndex * 2) + (u32)scriptThread))[0x19] = savedKind;
                { const u32 *p = &gScriptCmdCallbackTable; startScriptStep(scriptThread + 0x18, scriptThread + 0x22, *p); }
            }
        }
    }
}
