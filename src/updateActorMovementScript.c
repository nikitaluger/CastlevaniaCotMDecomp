extern void executeMoveCommand(void *, s32, s32);
extern void invokeScriptStep(void *, void *, u32);
extern void sub_080C31E8(void *, void *, s32, u32);
extern u32 gScriptCallbackTable[];
extern u32 gScriptStepCallbacks[];

/* Work state: +2 movement/collision flags; +0x10 is the horizontal velocity. */
struct WorkFlags { u8 pad[2]; u16 flags; };

/**
 * Per-frame actor update: runs movement command 0x2D82, then dispatches the
 * script handler for the collision result. A horizontal block stops the actor
 * and runs the normal step callback; a floor contact runs step callback 7.
 */
void updateActorMovementScript(void *actor)
{
    struct WorkFlags *work = (struct WorkFlags *)*(u8 **)((u8 *)actor + 0x3C);
    u32 xBlocked;

    executeMoveCommand(work, 0x2D82, 0);
    xBlocked = 1 & work->flags;
    if (xBlocked)
    {
        *(u32 *)((u8 *)work + 0x10) = 0;
        *(u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19) = 0;
        {
            u32 *handlerTable = gScriptCallbackTable;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *handlerTable);
        }
    }
    else if (4 & work->flags)
    {
        *(u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19) = xBlocked;
        {
            u32 *handlerTable = gScriptStepCallbacks;
            sub_080C31E8((u8 *)actor + 0x18, (u8 *)actor + 0x22, 7, *handlerTable);
        }
    }
}
