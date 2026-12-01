struct GlobalFlagState { u8 pad[0x24]; u32 f24; u16 f28; };
extern struct GlobalFlagState gMainWorkspace;
extern u8 gGameStatus[];
extern u8 gCameraState[];
struct SpawnEntry { void *p0; void *p1; u8 rest[0x58 - 8]; };
struct SpawnEntryTable { u8 pad[0x18]; struct SpawnEntry entries[1]; };
extern struct SpawnEntryTable gCountdownAdjustmentTable;

void startEffectTimer(void *, s32, void *);
void sub_08005E80(s32);
void sub_080C31E8(void *, void *, s32, s32);

/* Advance an effect's two-step spawn sequence when its character/state condition
   holds: bind the matching entry pointer to the target and play a cue sound. */
/* Advances an effect's spawn phases when a workspace/camera flag matches, binds countdown table entries, plays a cue, and steps the script. */ s32 advanceEffectSpawnPhase(void *entity, void *unusedArg, u8 *effectState, void *targetObj) {
    s32 phase;
    u32 stateFlagsBase = (u32)gGameStatus;
    u32 cameraOffset;

    if (gMainWorkspace.f24 != 0 ?
        (gMainWorkspace.f28 & *(u16 *)(stateFlagsBase + 0x3BE)) :
        (cameraOffset = 0x146C, *(u16 *)((u32)gCameraState + cameraOffset) & *(u16 *)(stateFlagsBase + 0x3BE))) {
        phase = *(s32 *)(effectState + 0x4C);
        switch (phase) {
        case 0: {
            *(s32 *)(effectState + 0x40) = phase;
            *(s32 *)((u8 *)targetObj + 0x0C) = (s32)gCountdownAdjustmentTable.entries[*(s32 *)(effectState + 0x44)].p0;
            *(s32 *)(effectState + 0x4C) = 1;
            *(s32 *)(effectState + 0x50) = phase;
            startEffectTimer(effectState + 0x28, 0, (void *)0x084FCA84);
            sub_08005E80(0x1C3);
            *(u8 *)(2 * (u32)(s16)*(u16 *)((u8 *)entity + 0x22) + (u32)entity + 0x19) = (u8)phase;
            {
                void **litPtr = (void **)0x08671BD0;
                sub_080C31E8((u8 *)entity + 0x18, (u8 *)entity + 0x22, 0x28, (s32)*litPtr);
            }
            return 1;
        }
        case 1: {
            *(s32 *)((u8 *)targetObj + 0x0C) = (s32)gCountdownAdjustmentTable.entries[*(s32 *)(effectState + 0x44)].p1;
            *(s32 *)(effectState + 0x4C) = 2;
            *(s32 *)(effectState + 0x50) = 0;
            startEffectTimer(effectState + 0x28, 0, (void *)0x084FCA84);
            sub_08005E80(0x1C3);
            return 1;
        }
        default:
            return 0;
        }
    }
    return 0;
}
