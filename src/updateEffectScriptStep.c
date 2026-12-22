extern void playSound(s32 soundId);
extern void _call_via_r1(void *a, void *b);
extern void invokeScriptStep(void *a, void *b, s32 c);
extern u32 gScriptCallbackTable[];

/** Runs one step of an active scripted effect.
 *
 * When the effect's active flag at +0x74 is clear it does nothing.
 * Otherwise it marks the step done (+0x70), clears the effect value (+0x5C),
 * plays one of two sounds chosen by the flag at +0x6C, then advances the
 * script at +0x18: clears the current step's timer byte, invokes the script
 * step with the shared callback table, bumps the timer, and dispatches the
 * step opcode through the command handler table at +0x14.
 */
void updateEffectScriptStep(u8 *actor)
{
    if (*(u8 *)(actor + 0x74) == 0)
        return;

    {
        u8 *doneFlag = actor + 0x70;
        s32 zero = 0;
        *doneFlag = 1;
        *(s32 *)(actor + 0x5C) = zero;
    }

    if (*(u8 *)(actor + 0x6C) != 0)
        playSound(0x16D);
    else
        playSound(0x16C);

    {
        u8 *script;
        s32 *callbackTable;
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = 0;
        callbackTable = (s32 *)gScriptCallbackTable;
        script = actor + 0x18;
        invokeScriptStep(script, actor + 0x22, *callbackTable);
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
        script = script + *(s16 *)(actor + 0x22) * 2;
        _call_via_r1(actor, *(void **)((u32)*script * 4 + *(u32 *)(actor + 0x14)));
    }
}
