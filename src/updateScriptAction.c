struct S_02025358 { u8 _[0x0C]; u8 flag; };
extern struct S_02025358 D_02025358;
extern s32 gScriptCallbackTable;
extern s32 gMenuScriptCallback;
void *createChildObject(void *, s32);
void sub_080C31E0(void *, s32);
void invokeScriptStep(void *, void *, s32);
void sub_080C31E8(void *, void *, s32, s32);

/* Branch on a global mode flag: either jump to an alternate script table, or
 * spawn a helper and advance this actor's script. */
/**
 * Runs one script step of a scripted actor. Depending on the global script-mode flag it either
 * switches the actor to the alternate callback table, or spawns a child object, advances the per-step
 * timer and dispatches the current step opcode through the actor's step-handler table.
 */
void updateScriptAction(void *actor)
{
    u8 scriptMode = D_02025358.flag;
    if (scriptMode != 0) {
        *(u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2 + 0x17) = 0;
        {
            s32 *alternateCallbacks = (s32 *)0x08671BD8;
            sub_080C31E8((u8 *)actor + 0x18, (u8 *)actor + 0x22, 0, *alternateCallbacks);
        }
    } else {
        createChildObject(actor, 0x1F);
        *(u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2 + 0x19) = scriptMode;
        {
            s32 *stepCallbacks = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *stepCallbacks);
        }
        {
            u8 *stepTimerPtr = (u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor);
            stepTimerPtr[0x19] = (u8)(stepTimerPtr[0x19] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)((u8 *)actor + 0x22)) * 2;
            u8 *stepStream = (u8 *)actor + 0x18;
            u8 stepOpcode = *(stepStream + stepOffset);
            u8 **stepHandlerTable = *(u8 **)((u8 *)actor + 0x14);
            sub_080C31E0(actor, (s32)stepHandlerTable[stepOpcode]);
        }
    }
}
