s32 hitTestEntities(void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 sub_080C31E0(s32, s32);
void invokeScriptStep(void *, void *, u32);

void updateHitTestTargetTracker(void *arg0) {
    void *script;
    void *state;
    s32 callback;
    u8 *self = (u8*)arg0;

    script = *(void **)(self + 0x38);
    state = *(void **)(self + 0x3C);

    if (*(u32 *)((u8 *)state + 8) + 0x001FFFFFU > 0x023FFFFEU) goto skip;
    if (*(s32 *)((u8 *)state + 0xc) <= (s32)0xFFE00000) goto skip;
    if (*(s32 *)((u8 *)state + 0xc) <= 0x021FFFFF) goto cont;
    goto skip;

skip:
    callback = *(s32 *)((u8 *)arg0 + 0x24);
    goto dispatch;

cont:
    if (hitTestEntities(*(void **)((u8 *)state + 0x28)) != 0) {
        s32 newFlags = 1 | *(u16 *)state;
        *(u16 *)state = newFlags;
    }
    if (*(u16 *)state & 1) {
        u32 *callbackTable;
        u8 *statePtr;
        u8 stateByte;
        s32 stateIndex;
        *(u8 *)((u8 *)*(void **)((u8 *)state + 0x28) + 0x01) = 0;
        {
            u8 *stateBytePtr;
            stateBytePtr = (u8 *)((u32)(*(s16 *)((u8 *)arg0 + 0x22)) * 2 + (u32)arg0);
            *(u8 *)(stateBytePtr + 0x19) = 0;
        }
        callbackTable = (u32 *)0x08671BB0;
        statePtr = (u8 *)arg0 + 0x18;
        invokeScriptStep(statePtr, (u8 *)arg0 + 0x22, *callbackTable);
        {
            u8 *stateBytePtr;
            stateBytePtr = (u8 *)((u32)(*(s16 *)((u8 *)arg0 + 0x22)) * 2 + (u32)arg0);
            *(u8 *)(stateBytePtr + 0x19) = *(u8 *)(stateBytePtr + 0x19) + 1;
        }
        stateIndex = (s32)(s16)(*(s16 *)((u8 *)arg0 + 0x22)) * 2;
        statePtr += stateIndex;
        stateByte = *statePtr;
        callback = *(s32 *)((u32)(stateByte * 4) + *(u32 *)((u8 *)arg0 + 0x14));
dispatch:
        sub_080C31E0((s32)arg0, callback);
        return;
    }

    if (updateObjectDisplayState(script, state) != 0) goto sync;
    {
        u8 *statePtr;
        u8 stateByte;
        s32 stateIndex;
        *(u32 *)((u8 *)arg0 + 0x14) = 0x086706D0;
        *(u16 *)((u8 *)arg0 + 0x22) = *(u16 *)((u8 *)arg0 + 0x22) + 1;
        {
            u8 *stateBytePtr;
            stateBytePtr = (u8 *)((u32)(*(s16 *)((u8 *)arg0 + 0x22)) * 2 + (u32)arg0);
            *(u8 *)(stateBytePtr + 0x19) = *(u8 *)(stateBytePtr + 0x19) + 1;
        }
        stateIndex = (s32)(s16)(*(s16 *)((u8 *)arg0 + 0x22)) * 2;
        statePtr = (u8 *)arg0;
        statePtr += 0x18;
        statePtr += stateIndex;
        stateByte = *statePtr;
        sub_080C31E0((s32)arg0, *(s32 *)((u32)(stateByte * 4) + *(u32 *)((u8 *)arg0 + 0x14)));
        *(u16 *)((u8 *)arg0 + 0x22) = *(u16 *)((u8 *)arg0 + 0x22) - 1;
    }
sync:
    syncSpriteToWorldPosition(arg0, script);
}
