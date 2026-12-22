s32 allocWorkSlot(void *, s32, s32, s32);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/**
 * Run the next script command for an actor: reserve its script work slot, invoke the sub-script
 * callback, then advance the step index and dispatch the command handler from the table at +0x14. When
 * the slot cannot be allocated it just calls the actor's pending handler at +0x24.
 */
void dispatchScriptCommand(void *actor)
{
    if (allocWorkSlot(actor, 0, 0x3C, 3) == 0) {
        sub_080C31E0(actor, *(void **)((u8 *)actor + 0x24));
        return;
    }

    {
        s16 stepIndex = *(s16 *)((u8 *)actor + 0x22);
        ((u8 *)actor)[stepIndex * 2 + 0x19] = 0;
        {
            void **callbackTable = &gScriptCallbackTable;
            u8 *scriptBase = (u8 *)actor + 0x18;
            invokeScriptStep(scriptBase, (u8 *)actor + 0x22, *callbackTable);

            stepIndex = *(s16 *)((u8 *)actor + 0x22);
            ((u8 *)actor)[stepIndex * 2 + 0x19]++;

            stepIndex = *(s16 *)((u8 *)actor + 0x22);
            scriptBase = scriptBase + stepIndex * 2;
            sub_080C31E0(actor, *(void **)(*(u8 **)((u8 *)actor + 0x14) + scriptBase[0] * 4));
        }
    }
}
