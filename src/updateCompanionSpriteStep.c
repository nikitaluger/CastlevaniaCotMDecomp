extern s32 sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u32 gTrigFuncTable;
extern u32 gScriptCmdCallbackTable;
extern u32 gScriptEventCallbackTable;
struct S_02025FF0_CC { u8 _0[0x18A8]; u8 f18A8; };
extern struct S_02025FF0_CC gMainWorkspace;
struct S_02021E90_CC { u8 _0[0x1278]; u32 f1278; u32 f127C; };
extern struct S_02021E90_CC gCameraState;

/* If flag 8 is set, offset the companion sprite from its script base by a
 * trig-scaled X distance and fixed Y offset, apply the camera-relative screen
 * correction, clear two slot flag bytes, and chain to the timer-callback and
 * script-event handlers. */
void updateCompanionSpriteStep(u8 *actor)
{
    u32 zero;
    u8 *sprite;
    u8 *work;
    u8 *control;
    u8 *params;
    u8 *cameraBase;
    s32 scale;
    u8 *slotPtr;
    u8 *flagPtr;
    u8 *scriptPtr;
    u8 *stepIndexPtr;
    u32 *timerHandlerPtr;
    u32 *trigTablePtr;

    sprite = *(u8 **)(actor + 0x38);
    work = *(u8 **)(actor + 0x3C);
    control = work + 0x48;
    if (*(u16 *)(actor + 0x64) & 8) {
        trigTablePtr = &gTrigFuncTable;
        scale = sub_080C31E0((void *)((u32) * (u16 *)(*(u8 **)(control + 0x10) + 4)), (void *)*trigTablePtr);
        params = *(u8 **)(control + 0x10);
        *(s32 *)(work + 8) = *(s32 *)(work + 0x48) + *(s16 *)(params + 6) * scale;
        *(s32 *)(work + 0x0C) = *(s32 *)(control + 4) + (*(s16 *)(params + 2) << 16);
        *(u32 *)(control + 0x0C) = *(u16 *)(params + 4);
        cameraBase = (u8 *)&gCameraState;
        { u32 k = 0x1278; *(u32 *)(sprite + 0x14) = *(u32 *)(work + 8) - ((*(u32 *)(cameraBase + k + ((gMainWorkspace.f18A8 + 1) << 6)) + 0x8000) & 0xFFFF0000); }
        { u32 k = 0x127C; *(u32 *)(sprite + 0x18) = *(u32 *)(work + 0x0C) - ((*(u32 *)(cameraBase + k + ((gMainWorkspace.f18A8 + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000); }
        slotPtr = (u8 *)(*(s16 *)(actor + 0x22) * 2 + (u32)actor);
        zero = 0;
        slotPtr[0x19] = (u8)zero;
        timerHandlerPtr = &gScriptCmdCallbackTable;
        scriptPtr = actor + 0x18;
        stepIndexPtr = actor + 0x22;
        startScriptStep(scriptPtr, stepIndexPtr, (s32)*timerHandlerPtr);
        flagPtr = (u8 *)(*(s16 *)(actor + 0x22) * 2 + (u32)actor);
        flagPtr[0x1B] = (u8)zero;
        sub_080C31E8(scriptPtr, stepIndexPtr, 0, (s32)gScriptEventCallbackTable);
    }
}
