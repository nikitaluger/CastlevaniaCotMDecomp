/*
 * Script step: allocate the actor's work object of type 0x54 and abort the
 * script if that fails; otherwise clear the pose flags byte and dispatch the
 * next script step's handler.
 */
void allocWorkSlot(void *, s32, s32, s32);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

struct Work {
    u8 pad[0x48];
    u8 poseFlags;
};

/**
 * Script step that allocates the actor's work object: on failure it jumps to the abort handler,
 * otherwise it clears the pose flags, runs the current script step, bumps the step index and
 * dispatches the next handler from the step table.
 */
void initActorWork(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *scriptEntryPtr;
    s32 *stepHandlers;
    struct Work *work;

    allocWorkSlot(actor, 0, 0x54, 0);
    work = (struct Work *)*(u32 *)(self + 0x3C);
    if (work == NULL) {
        sub_080C31E0(actor, *(void **)(self + 0x24));
        return;
    }
    work->poseFlags = 0;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    stepHandlers = (s32 *)0x08671BB0;
    scriptEntryPtr = self + 0x18;
    invokeScriptStep(scriptEntryPtr, self + 0x22, *stepHandlers);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
    scriptEntryPtr += *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(actor, *(void **)((u8 *)*(u32 *)(self + 0x14) + *(u8 *)scriptEntryPtr * 4));
}
