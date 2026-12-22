/*
 * Actor script step: when the script byte reaches the end code, clear the
 * blend level, advance the script, invoke the next script step and switch to
 * the next state; otherwise set the blend level from the fade ramp table.
 */
void sub_080C31E0(void *, u32);
void invokeScriptStep(void *, void *, u32);

extern u16 gCrossfadeGfxState[];
extern u8 D_080C98A6[];
extern u32 gScriptCallbackTable;

#define END_BYTE     0x0A
#define COUNT_START  0x10

void updateFadeScriptStep(void *actor) {
    s16 scriptIndex = *(s16 *)((u8 *)actor + 0x22);
    u8 *scriptEntry = (u8 *)((s32)(scriptIndex * 2) + (s32)actor);
    u8 *scriptPtr;
    u32 *callbackTable;

    if (scriptEntry[0x19] == END_BYTE) {
        gCrossfadeGfxState[4] = 0;
        {
            s16 i = *(s16 *)((u8 *)actor + 0x22);
            *(u8 *)((u8 *)actor + i * 2 + 0x19) = 0;
        }
        callbackTable = &gScriptCallbackTable;
        scriptPtr = (u8 *)actor + 0x18;
        invokeScriptStep(scriptPtr, (u8 *)actor + 0x22, *callbackTable);
        {
            s16 i = *(s16 *)((u8 *)actor + 0x22);
            u8 *scriptBytePtr = (u8 *)((s32)(i * 2) + (s32)actor);
            scriptBytePtr[0x19] = scriptBytePtr[0x19] + 1;
        }
        {
            s16 i = *(s16 *)((u8 *)actor + 0x22);
            u8 scriptByte;
            u32 *stateTable;
            scriptPtr += i * 2;
            scriptByte = scriptPtr[0];
            stateTable = *(u32 **)((u8 *)actor + 0x14);
            sub_080C31E0(actor, stateTable[scriptByte]);
        }
    } else {
        volatile u16 *blendState = gCrossfadeGfxState;
        u8 *fadeTable = D_080C98A6;
        u8 scriptValue = scriptEntry[0x19];
        s32 tableIndex = (s32)scriptValue - 1;
        u8 blendLevel = fadeTable[tableIndex];
        blendState[4] = (u16)(COUNT_START - blendLevel);
    }
}
