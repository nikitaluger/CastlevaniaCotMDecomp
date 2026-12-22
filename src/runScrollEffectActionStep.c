void startEffectTimer(void *, s32, u32);
void *spawnEntity(void *, s32, s32, s32);
s32 sub_080C31E0(s32, s32);
void invokeScriptStep(void *, void *, u32);

struct ActorResourceEntry { u32 data; u32 aux; };
extern struct ActorResourceEntry gActorResourceTable[];
struct MainWorkspaceFlags { u8 _0[0x24]; u32 useAlt; u8 _1[2]; volatile u16 flags; };
extern struct MainWorkspaceFlags gMainWorkspace;
struct CameraFlags { u8 _pad[0x146E]; volatile u16 flags; };
extern struct CameraFlags gCameraState;

/* Run one script-driven action step: arm a timer with the actor's resource,
 * spawn the kind-0x27 effect, mirror the active scroll flag onto the parent,
 * then clear and advance the script step and dispatch its next handler. */
void runScrollEffectActionStep(u8 *actor) {
    u8 *state;
    u8 *parent;
    void *spawned;

    state = *(u8 **)(actor + 0x6C);
    parent = *(u8 **)(actor + 0x38);

    startEffectTimer(state + 0x2C, 0, gActorResourceTable[0xD9].data);
    spawned = spawnEntity(actor, 0x27, 0x0A, 0x12);
    if (spawned != 0) {
        *(u32 *)((u8 *)spawned + 0x7C) = *(u32 *)(state + 0xBC);
    }

    if ((gMainWorkspace.useAlt != 0 ? gMainWorkspace.flags : gCameraState.flags) & 0x10) {
        if (*(u16 *)(parent + 2) & 0x10)
            *(u16 *)(parent + 2) &= 0xFFEF;
    }

    if ((gMainWorkspace.useAlt != 0 ? gMainWorkspace.flags : gCameraState.flags) & 0x20) {
        if ((*(u16 *)(parent + 2) & 0x10) == 0)
            *(u16 *)(parent + 2) |= 0x10;
    }

    {
        u8 *scriptPtr;
        u8 opcode;
        s32 pcOffset;
        u32 *callbackTable;
        *(u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor + 0x19) = 0;
        callbackTable = (u32 *)0x08671BB0;
        scriptPtr = actor + 0x18;
        invokeScriptStep(scriptPtr, actor + 0x22, *callbackTable);
        {
            u8 *stepEntry;
            stepEntry = (u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor);
            *(u8 *)(stepEntry + 0x19) = *(u8 *)(stepEntry + 0x19) + 1;
        }
        pcOffset = (s32)(s16)(*(s16 *)(actor + 0x22)) * 2;
        scriptPtr += pcOffset;
        opcode = *scriptPtr;
        sub_080C31E0((s32)actor, *(s32 *)((u32)(opcode * 4) + *(u32 *)(actor + 0x14)));
    }
}
