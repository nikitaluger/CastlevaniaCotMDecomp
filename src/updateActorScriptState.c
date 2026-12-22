extern u8 gMainWorkspace[];
extern u8 actorStateAnimationTable[];
extern u8 gScriptCallbackTable[];
extern u8 gScriptStepCallbacks[];
extern void setObjectAnimationFrame(void *, void *, s16, s32);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);

/**
 * Advances a scripted actor's per-frame state: bails out while the state's mode flags say busy or the
 * workspace gate is not ready, then either runs the special step-5 script path or applies the state's
 * animation frame and starts the next script command.
 */
void updateActorScriptState(void *arg0)
{
    u8 *script = (u8 *)arg0;
    u8 *sprite = *(u8 **)(script + 0x38);
    u8 *stateRef = *(u8 **)(script + 0xAC);
    u8 *work = *(u8 **)(script + 0x3C);
    u8 *work1c = work + 0x1C;
    u16 one;
    u16 modeFlags;
    u16 abortFlag;
    u16 zero;
    u8 *scriptPtr;
    u8 *animTable;
    s32 *stepCallbacks;
    s32 *commandCallbacks;
    u32 workspaceOffset;
    u32 animOffset;

    stateRef = *(u8 **)(stateRef + 4);
    modeFlags = *(u16 *)(stateRef + 6);
    one = 1;
    do { } while (0);
    abortFlag = one & modeFlags;
    if (abortFlag != 0)
        return;

    if ((modeFlags & 2) != 0)
    {
        workspaceOffset = 0xC6 << 5;
        if (*(s16 *)(gMainWorkspace + workspaceOffset) != 2)
            return;
    }

    if ((modeFlags & 4) != 0)
    {
        if (*(s16 *)(work + 0x14) != 1)
            return;
        script[*(s16 *)(script + 0x22) * 2 + 0x19] = abortFlag;
        stepCallbacks = (s32 *)gScriptStepCallbacks;
        scriptPtr = script + 0x18;
        sub_080C31E8(scriptPtr, script + 0x22, 5, *stepCallbacks);
        script[*(s16 *)(script + 0x22) * 2 + 0x19] = script[*(s16 *)(script + 0x22) * 2 + 0x19] + 1;
        scriptPtr += *(s16 *)(script + 0x22) * 2;
        sub_080C31E0(script, *(s32 *)(*(u8 **)(script + 0x14) + *scriptPtr * 4));
    }
    else
    {
        animTable = actorStateAnimationTable;
        animOffset = *(s32 *)work * 4;
        animTable += 2;
        setObjectAnimationFrame(sprite, work1c, *(s16 *)(animTable + animOffset), 0);
        zero = 0;
        *(u16 *)(work + 0x16) = one;
        script[*(s16 *)(script + 0x22) * 2 + 0x19] = zero;
        commandCallbacks = (s32 *)gScriptCallbackTable;
        invokeScriptStep(script + 0x18, script + 0x22, *commandCallbacks);
    }
}
