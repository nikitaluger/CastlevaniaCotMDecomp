extern void allocWorkSlot(void *, s32, s32, s32);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Script step advance: marks the work state's mode byte (offset 0) as 1,
 * resets the step counter, advances the script and dispatches the handler for
 * the new step; if the work object is missing it runs the fallback handler instead. */
/**
 * Advances an entity's script by one step: allocates its work slot, marks the work state active,
 * resets the current step's counter, dispatches the step handler through the callback table, then
 * bumps the counter and calls the handler for the new script command. If the entity has no work
 * object, it just calls the fallback handler at +0x24.
 */
void beginScriptStep(void *entity)
{
    s16 stepIndex;
    u8 *stepPtr;
    u8 *workState;
    s32 zeroByte;

    allocWorkSlot(entity, 0, 0x54, 0);

    if (*(u32 *)((u8 *)entity + 0x3C) == 0) {
        /* No work object: run the fallback handler from the object's aux pointer. */
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
        return;
    }

    workState = *(u8 **)((u8 *)entity + 0x3C);
    workState += 0x48;
    zeroByte = 0;
    workState[0] = 1;

    stepIndex = *(s16 *)((u8 *)entity + 0x22);
    ((u8 *)entity)[stepIndex * 2 + 0x19] = zeroByte;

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
