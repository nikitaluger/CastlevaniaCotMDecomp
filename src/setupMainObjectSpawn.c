/* Initializes a main-object spawn: places it at a camera-indexed position,
 * spawns a helper object, initializes its state, fires child callbacks,
 * and installs the next timer step. */
struct Rec64 { u32 a; u32 b; u8 pad[0x38]; };
struct S_02025FF0_AC { u8 _0[0x18A8]; u8 idx; u8 _1[0x13]; u16 f; };
extern struct S_02025FF0_AC gMainWorkspace;
struct S_02021E90_AC { u8 _0[0x1278]; struct Rec64 recs[1]; };
extern struct S_02021E90_AC gCameraState;
extern u32 gScriptCmdCallbackTable;
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);
extern s32 spawnType1AFObject(s32, s32);
extern void initHomingState(void *, void *, void *);
extern void sub_080ACEBC(void *, void *);
extern void activateType1AAObjects(void);

void setupMainObjectSpawn(void *entity) {
    u8 *entityBytes = entity;
    u8 *state = *(u8 **)(entityBytes + 0x3C);
    u8 *stateBase = 0x48 + state;
    u8 *worldX;
    u8 *worldY;
    u8 *child;
    u32 i;
    u32 *slotPtr;
    u32 slotObj;
    u32 *callbackTable;
    s16 scriptStep;

    gMainWorkspace.f = 0;
    worldX = state + 0x234;
    *(u32 *)worldX = gCameraState.recs[gMainWorkspace.idx + 1].a + (0xF1 << 15);
    worldY = state + 0x238;
    *(u32 *)worldY = gCameraState.recs[gMainWorkspace.idx + 1].b + (0x9E << 14);
    *(u32 *)(state + 0xC8) = spawnType1AFObject(*(u32 *)worldX, *(u32 *)worldY);
    initHomingState(entityBytes, state, state + 0xC8);
    sub_080ACEBC(state + 0xC8, state + 0x98);
    activateType1AAObjects();
    child = *(u8 **)(stateBase + 0x50);
    sub_080C31E0(child, *(u32 *)(child + 0x24));
    child = *(u8 **)(stateBase + 0x54);
    sub_080C31E0(child, *(u32 *)(child + 0x24));
    child = *(u8 **)(stateBase + 0x58);
    sub_080C31E0(child, *(u32 *)(child + 0x24));
    i = 0;
    slotPtr = (u32 *)(state + 0xA4);
    do {
        slotObj = *slotPtr++;
        sub_080C31E0((void *)slotObj, *(u32 *)(slotObj + 0x24));
        i++;
    } while (i <= 1);
    child = *(u8 **)(stateBase + 0x2C);
    sub_080C31E0(child, *(u32 *)(child + 0x24));
    *(u32 *)(entityBytes + 0x04) = 0;
    scriptStep = *(s16 *)(entityBytes + 0x22);
    *(u8 *)(entityBytes + scriptStep * 2 + 0x19) = 0;
    callbackTable = (u32 *)0x08671BB0;
    startScriptStep(entityBytes + 0x18, entityBytes + 0x22, *callbackTable);
}
