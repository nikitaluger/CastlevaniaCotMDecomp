extern void allocWorkSlot(void *, s32, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/**
 * Same script-step entry as beginScriptStep, but it marks the work state with mode 2: allocates the
 * work slot, resets the current step's counter, dispatches the step handler through the callback
 * table, bumps the counter, then calls the handler for the new script command. Falls back to the
 * handler at +0x24 when the entity has no work object.
 */
void beginScriptStepMode2(void *entity)
{
    s16 stepIndex;
    u8 *stepPtr;
    u8 *workState;
    s32 zeroByte;

    allocWorkSlot(entity, 0, 0x54, 0);

    if (*(u32 *)((u8 *)entity + 0x3C) == 0) {
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
        return;
    }

    workState = *(u8 **)((u8 *)entity + 0x3C);
    workState += 0x48;
    zeroByte = 0;
    workState[0] = 2;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    ((u8 *)entity)[stepIndex * 2 + 0x19] = zeroByte;

    {
        void **lit = &gScriptCallbackTable;
        stepPtr = (u8 *)entity + 0x18;
        invokeScriptStep(stepPtr, (u8 *)entity + 0x22, *lit);
    }

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    ((u8 *)entity)[stepIndex * 2 + 0x19]++;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    stepPtr = stepPtr + stepIndex * 2;
    sub_080C31E0(entity, *(void **)(*(u32 *)((u8 *)entity + 0x14) + stepPtr[0] * 4));
}
