extern u8 gMainWorkspace[];
extern void _call_via_r1(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

/* Steps the actor's script engine: sets a work flag from a main-workspace
 * value, resets the current script frame's state byte, runs the shared
 * script-step callback, then dispatches the frame's command handler from the
 * table at actor+0x14. */
void executeActorScriptCommand(void *actorObject)
{
    u8 *actor = (u8 *)actorObject;
    u8 *work = *(u8 **)(actor + 0x3C);
    s32 *workFlag = (s32 *)(work + 0x48);
    u8 *workspace = gMainWorkspace;
    s32 workspaceValue = *(s32 *)(workspace + 0x174C);
    u8 *script;

    if (workspaceValue <= 0xFFFFFF) workFlag[14] = 0; else workFlag[14] = 1;

    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
    {
        s32 *callbackTable = (s32 *)0x08671BB0;
        script = actor + 0x18;
        invokeScriptStep(script, actor + 0x22, *callbackTable);
    }
    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) += 1;
    script += (*(s16 *)(actor + 0x22)) * 2;
    _call_via_r1(actor, *(void **)(*(u32 *)(actor + 0x14) + *script * 4));
}
