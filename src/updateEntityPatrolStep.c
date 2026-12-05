extern s32 nextRandomWord(void);
extern void setPartsPeriodicSignalFlag(s32);
extern void setSpriteFacingToTarget(void *, s32);
extern void setObjectAnimation(void *, void *, s32, s32);
extern void startScriptStep(void *, void *, s32);
extern u32 gScriptCmdCallbackTable;
extern u32 gPoseScriptCallbacks;

/* Patrols an entity horizontally, randomly signaling parts and occasionally switching to a pose or resetting the script on opcode 0x3C. */ void updateEntityPatrolStep(void *scriptThread)
{
    void *thread = scriptThread;
    void *sprite = *((void **) (((u8 *) thread) + 0x38));
    void *work = *((void **) (((u8 *) thread) + 0x3C));
    void *animTrack = (void *) (((u8 *) work) + 0x34);
    void *stepState = (void *) (((u8 *) work) + 0x48);
    u32 *handlerAddr;
    s16 idx2;

    {
        if (!(*((u8 *) ((((u8 *) thread) + (*((s16 *) (((u8 *) thread) + 0x22)) * 2)) + 0x19)) & 2)) {
            *((s32 *) (((u8 *) work) + 8)) += 0x10000;
        } else {
            *((s32 *) (((u8 *) work) + 8)) -= 0x10000;
        }
    }
    if ((nextRandomWord() & 0x3F) == 0) {
        setPartsPeriodicSignalFlag(*((s32 *) (((u8 *) stepState) + 8)));
    }
    {
        s16 stepIndex = *((s16 *) (((u8 *) thread) + 0x22));
        u8 opcode = *((u8 *) ((((u8 *) thread) + (stepIndex * 2)) + 0x19));
        if (opcode == 0x3C) {
            if ((nextRandomWord() & 1) == 0) {
                idx2 = *((s16 *) (((u8 *) thread) + 0x22));
                *((u8 *) ((((u8 *) thread) + (idx2 * 2)) + 0x19)) = 0;
                handlerAddr = &gScriptCmdCallbackTable;
                startScriptStep(((u8 *) thread) + 0x18, ((u8 *) thread) + 0x22, *handlerAddr);
            } else {
                setSpriteFacingToTarget(sprite, *((s32 *) (((u8 *) work) + 8)));
                setObjectAnimation(sprite, animTrack, 0, 0);
                idx2 = *((s16 *) (((u8 *) thread) + 0x22));
                *((u8 *) ((((u8 *) thread) + (idx2 * 2)) + 0x19)) = 0;
                handlerAddr = &gPoseScriptCallbacks;
                startScriptStep(((u8 *) thread) + 0x18, ((u8 *) thread) + 0x22, *handlerAddr);
            }
        }
    }
}
