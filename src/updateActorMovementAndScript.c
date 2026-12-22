extern s32 executeMoveCommand(void *, s32, s32);
extern void _call_via_r3(void *, void *, s32, void *);
extern void invokeScriptStep(void *, void *, s32);

/**
 * Run this actor's movement for the frame, merge its collision flags into the
 * sprite flags, then dispatch by result: a hit carrying flag 4 runs the step
 * callback, a hit carrying flag 1 clears the velocity and runs the script step.
 */
void updateActorMovementAndScript(u8 *actor)
{
    u8 *physics = *((u8 **)(actor + 0x3C));
    u8 *sprite = physics + 0x48;
    u16 combinedFlags;
    u8 zero;
    u16 moveFlags;
    u16 flag4;
    s32 *callbackTable;

    executeMoveCommand(physics, 0x16C1, 0);
    combinedFlags = *(u16 *)(sprite + 2) | *(u16 *)(physics + 2);
    zero = 0;
    *(u16 *)(sprite + 2) = combinedFlags;
    moveFlags = *(u16 *)(physics + 2);
    flag4 = (u16)(moveFlags & 4);
    if (flag4 != 0) {
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = zero;
        callbackTable = (s32 *)0x08671BD0;
        _call_via_r3(actor + 0x18, actor + 0x22, 0, (void *)(*callbackTable));
    } else if ((moveFlags & 1) != 0) {
        *(s32 *)(physics + 0x10) = flag4;
        *(u16 *)(sprite + 2) = flag4;
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) = zero;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(actor + 0x18, actor + 0x22, *callbackTable);
    }
}
