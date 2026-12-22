s32 absXFromFocus(s32);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

/* Script-step setup with a distance gate: when the owner requests it and the
 * entity is within range of the camera target, give it a forward speed; then
 * clear the step byte, run the script interpreter, advance the step byte and
 * dispatch the handler for the new step. */
/**
 * Runs one script step for an actor. When the owner enables the distance gate and the actor is within
 * range of the camera focus it is given a forward speed, otherwise the step is skipped; then it clears
 * the step's sub-index, runs the script interpreter, advances the sub-index and dispatches the handler
 * registered for the new step.
 */
void runScriptStepForActor(void *actor)
{
    u8 *actorBytes = actor;
    u8 *actorState;
    u32 *owner;
    u32 *ownerData;

    owner = *(u32 **)(actorBytes + 0xAC);
    actorState = *(u8 **)(actorBytes + 0x3C);
    ownerData = *(u32 **)((u8 *)owner + 4);
    if (*(u16 *)((u8 *)ownerData + 6) & 0x100) {
        if (absXFromFocus(*(s32 *)(actorState + 8)) <= 0x400000) {
            *(s32 *)(actorState + 0x14) = 0x40000;
        } else {
            return;
        }
    }

    {
        u8 *stepTable;
        s32 *scriptHandlers;
        *(u8 *)(actorBytes + *(s16 *)(actorBytes + 0x22) * 2 + 0x19) = 0;
        scriptHandlers = (s32 *)0x08671BB0;
        stepTable = actorBytes + 0x18;
        invokeScriptStep(stepTable, actorBytes + 0x22, *scriptHandlers);
        *(u8 *)(actorBytes + *(s16 *)(actorBytes + 0x22) * 2 + 0x19) += 1;
        stepTable = stepTable + *(s16 *)(actorBytes + 0x22) * 2;
        sub_080C31E0(actor, *(void **)((u32)*stepTable * 4 + *(u32 *)(actorBytes + 0x14)));
    }
}
