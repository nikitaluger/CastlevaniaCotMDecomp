extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Script step transition: sets the mode flag from the linked state word
 * (0xFF when it is empty, 1 otherwise), clears the mode byte and the step
 * counter, advances the script and runs the handler for the new step. */
/**
 * Script step transition: sets the mode flag from the linked state word (0xFF when it is empty, 1
 * otherwise), clears the mode byte and the step counter, advances the script and runs the handler for
 * the new step.
 */
void transitionScriptStep(void *arg0) {
    u8 *actor = (u8 *)arg0;
    u8 *stepPtr;
    s32 *scriptCallbacks;

    if (*(u16 *)(*(u32 *)(*(u32 *)(actor + 0xAC) + 0x04) + 0x06) == 0) {
        *(u8 *)(actor + 0x70) = 0xFF;
    } else {
        *(u8 *)(actor + 0x70) = 0x01;
    }
    *(u8 *)(actor + 0x6C) = 0;
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
    scriptCallbacks = (s32 *)0x08671BB0;
    stepPtr = actor + 0x18;
    invokeScriptStep(stepPtr, actor + 0x22, *scriptCallbacks);
    *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
    stepPtr = stepPtr + *(s16 *)(actor + 0x22) * 2;
    {
        u8 handlerIndex = *stepPtr;
        void *handlerTable = *(void **)(actor + 0x14);
        sub_080C31E0(actor, *(void **)((u8 *)handlerTable + handlerIndex * 4));
    }
}
