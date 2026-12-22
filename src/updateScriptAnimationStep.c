extern s32 setAnimationFrame(s32, s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u32 gScriptCallbackTable[];

/* Advances the animation; when its state has bit 2 set, switches animation,
 * resets the work's motion state and fires the script callback. */
/**
 * Advances a script thread's sprite animation and, when the animation signals completion (bit 2),
 * switches to the next animation frame, resets motion/state fields, and invokes the next script step
 * via the callback table.
 */
void updateScriptAnimationStep(void *scriptThread) {
    s32 *threadWords = (s32 *)scriptThread;
    void *spriteObj = (void *)threadWords[14]; /* 0x38 */
    void *state = (void *)threadWords[15]; /* 0x3C */
    void *animState = (void *)((u8 *)state + 0x34);
    void *subState = (void *)((u8 *)state + 0x48);
    int zero = 0;
    *(s32 *)((u8 *)state + 0x10) = 0;
    setAnimationFrame((s32)spriteObj, (s32)animState, 0x0E, 0);
    if (2 & *(u8 *)animState) {
        setAnimationFrame((s32)spriteObj, (s32)animState, 0x12, 1);
        *(s32 *)((u8 *)state + 0x14) = 0;
        *(s32 *)((u8 *)state + 0x0C) = *(s32 *)((u8 *)state + 0x0C) + 0x1B0000;
        *(s32 *)((u8 *)subState + 0x08) = 0x2221;
        *(s16 *)((u8 *)subState + 0x06) = 0;
        *(s32 *)((u8 *)subState + 0x0C) = 0;
        *(u16 *)((u8 *)state + 0x04) = (u16)(0xFEFF & *(u16 *)((u8 *)state + 0x04));
        *(s8 *)((u8 *)scriptThread + 0x19 + *(s16 *)((u8 *)scriptThread + 0x22) * 2) = 0;
        {
            void **callbackEntry = &gScriptCallbackTable[0];
            invokeScriptStep((u8 *)scriptThread + 0x18, (u8 *)scriptThread + 0x22, *callbackEntry);
        }
    }
}
