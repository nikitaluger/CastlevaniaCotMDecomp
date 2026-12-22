extern void allocWorkSlot(void *, s32, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Script step advance with mode 2: marks the work state's mode byte, resets the
 * step counter, advances the script and dispatches the handler for the new
 * step; if the work object is missing it runs the fallback handler instead. */
/**
 * Enters one script step with work-state mode 2: allocates the entity's work slot, marks the mode
 * byte, resets the step's frame counter, invokes the step callback, bumps the counter and dispatches
 * the step handler from the entity's jump table; falls back to the entity's handler if the work state
 * is missing.
 */
void enterScriptStepMode2(void *entity)
{
    s16 stepIndex;
    u8 *stepPtr;
    u8 *modeState;
    s32 zero;

    allocWorkSlot(entity, 0, 0x64, 0);

    if (*(u32 *)((u8 *)entity + 0x3C) == 0) {
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
        return;
    }

    modeState = *(u8 **)((u8 *)entity + 0x3C);
    modeState += 0x48;
    zero = 0;
    modeState[9] = 2;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    ((u8 *)entity)[stepIndex * 2 + 0x19] = zero;

    {
        void **scriptHandlers = &gScriptCallbackTable;
        stepPtr = (u8 *)entity + 0x18;
        invokeScriptStep(stepPtr, (u8 *)entity + 0x22, *scriptHandlers);
    }

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    ((u8 *)entity)[stepIndex * 2 + 0x19]++;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    stepPtr = stepPtr + stepIndex * 2;
    sub_080C31E0(entity, *(void **)(*(u32 *)((u8 *)entity + 0x14) + stepPtr[0] * 4));
}
