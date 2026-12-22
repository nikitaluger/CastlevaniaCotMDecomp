/* identical to initScriptActorSpawn (matched), with its names changed by decompdecomp */
extern u16 D_03000830[];
extern u32 D_08671BB0[];

struct S_02025FF0 { u8 _[0x18C2]; u16 w; };
extern struct S_02025FF0 gMainWorkspace;

s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void invokeScriptStep(void *, void *, u32);

typedef struct Rec_sub_08081F10_newActor {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x18];
    u32 m1C;
} Rec_sub_08081F10_newActor;
/**
 * Allocates a work slot and sprite actor for a script-spawned object, initializes actor fields and
 * script state, then advances and dispatches the next script command.
 */
void setupScriptSpawnedActor(u8 *scriptCtx)
{
    void **scriptHandlerTable;
    Rec_sub_08081F10_newActor *actor;
    u8 *scriptDataPtr;
    u32 cmdOpcode;

    if (allocWorkSlot(scriptCtx, 0, 0x68, 3) == 0) {
        ((void (*)(u8 *))*(u32 *)(scriptCtx + 0x24))(scriptCtx);
        return;
    }
    actor = allocSpriteObject();
    if (actor == NULL) {
        cleanupFailedEffectSpawn(scriptCtx);
        return;
    }
    *(u32 *)(scriptCtx + 0x38) = (u32)actor;
    actor->m1C = 0x80000004;
    actor->m2 |= 0x400;
    *(u16 *)actor = gMainWorkspace.w;
    D_03000830[3] = 0x1000;
    (scriptCtx + (*(s16 *)(scriptCtx + 0x22)) * 2)[0x19] = 0;
    scriptHandlerTable = (void **)D_08671BB0;
    scriptDataPtr = scriptCtx + 0x18;
    invokeScriptStep(scriptDataPtr, scriptCtx + 0x22, *scriptHandlerTable);
    (scriptCtx + (*(s16 *)(scriptCtx + 0x22)) * 2)[0x19] = (scriptCtx + (*(s16 *)(scriptCtx + 0x22)) * 2)[0x19] + 1;
    cmdOpcode = *(u8 *)(scriptDataPtr + ((*(s16 *)(scriptCtx + 0x22)) << 1));
    ((void (*)(u8 *))(((u32 *)*(u32 *)(scriptCtx + 0x14))[cmdOpcode]))(scriptCtx);
}
