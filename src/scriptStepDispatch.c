struct S_020278D0 { u8 _pad[0x65]; u8 modeIndex; };
extern struct S_020278D0 gMenuState;
extern u32 gGameModeHandlers[];
extern u32 gScriptStepCallbacks;

void _call_via_r1(void *a, void *fp);
void _call_via_r3(void *a, void *b, s32 c, void *fp);

/*
 * Per-frame script step dispatch: calls the current game mode's handler, clears
 * the active step's action byte, advances the script through its runner
 * callback, bumps the action byte and calls the handler for the new action from
 * the actor's handler table.
 */
void scriptStepDispatch(u8 *actor)
{
    u8 modeIndex;
    u8 *stepPtr;
    u32 *modeHandlers = gGameModeHandlers;
    u32 *scriptCb;

    modeIndex = gMenuState.modeIndex;
    _call_via_r1(actor, (void *)modeHandlers[modeIndex]);

    {
        s16 stepIndex = *(s16 *)(actor + 0x22);
        *(actor + stepIndex * 2 + 0x19) = 0;
    }

    scriptCb = &gScriptStepCallbacks;
    stepPtr = actor + 0x18;
    {
        void *stepIndexPtr = actor + 0x22;
        void *runStep = (void *)*scriptCb;
        _call_via_r3(stepPtr, stepIndexPtr, 4, runStep);
    }

    {
        s16 stepIndex = *(s16 *)(actor + 0x22);
        actor[stepIndex * 2 + 0x19] = actor[stepIndex * 2 + 0x19] + 1;
    }

    {
        s16 stepIndex = *(s16 *)(actor + 0x22);
        u8 action;
        stepPtr = stepPtr + stepIndex * 2;
        action = *stepPtr;
        _call_via_r1(actor, *(void **)(*(u32 *)(actor + 0x14) + action * 4));
    }
}
