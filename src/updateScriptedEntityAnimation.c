s32 checkActorViewBounds(void *, void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 sub_080C31E0(s32, s32);
void startScriptStep(void *, void *, u32);
extern u32 gScriptCmdCallbackTable;

/* Animation update: mirrors a child-object flag into the entity's state, dispatches a
 * handler, then calls the function selected by the per-animation state byte. */
void updateScriptedEntityAnimation(void *entity) {
    void *obj;
    void *state;

    obj = *(void **)((u8 *)entity + 0x38);
    state = *(void **)((u8 *)entity + 0x3C);
    if (checkActorViewBounds(obj, state) == 1) {
        sub_080C31E0((s32)entity, *(s32 *)((u8 *)entity + 0x24));
        return;
    }
    if (1 & *(u16 *)((u8 *)*(void **)((u8 *)state + 0x28) + 0x14)) {
        s32 flags = 1 | *(u16 *)state;
        *(u16 *)state = flags;
    }
    if (1 & *(u16 *)state) {
        u32 *handlerSlot;
        u8 *statePtr;
        u8 funcIndex;
        s32 idx;
        ((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2)[0x19] = 0;
        handlerSlot = &gScriptCmdCallbackTable;
        statePtr = (u8 *)entity + 0x18;
        startScriptStep(statePtr, (u8 *)entity + 0x22, *handlerSlot);
        ((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2)[0x19]++;
        idx = (s32)(s16)(*(s16 *)((u8 *)entity + 0x22)) * 2;
        statePtr += idx;
        funcIndex = *statePtr;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(funcIndex * 4) + *(u32 *)((u8 *)entity + 0x14)));
        return;
    }
    if (updateObjectDisplayState(obj, state) == 0) {
        u8 *statePtr;
        u8 funcIndex;
        s32 idx;
        *(u32 *)((u8 *)entity + 0x14) = 0x0866E66C;
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
        ((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2)[0x19]++;
        idx = (s32)(s16)(*(s16 *)((u8 *)entity + 0x22)) * 2;
        statePtr = (u8 *)entity;
        statePtr += 0x18;
        statePtr += idx;
        funcIndex = *statePtr;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(funcIndex * 4) + *(u32 *)((u8 *)entity + 0x14)));
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
    }
    syncSpriteToWorldPosition(entity, obj);
}
