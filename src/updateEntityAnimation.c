s32 sub_08013558(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void applySpritePaletteVariant(void *, void *);
void sub_080C31E8(void *, void *, u32, u32);
void sub_08013C8C(void *, void *);
s32 checkActorViewBounds(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
s32 sub_080C31E0(s32, s32);

/* Animation update: advances an entity's animation/state bytes, dispatches per-frame
 * handlers, and calls the entity's update function when the animation finishes. */
/* Animation update: advances an entity's animation/state bytes, dispatches per-frame handlers, and calls the entity's update function when the animation finishes. */ void updateEntityAnimation(void *entity) {
    void *obj;
    void *state;
    u8 *stateBytePtr;
    u32 *handlerSlot;
    u8 *stateByteBase;
    u8 funcIndexByte;
    u32 funcTable;
    s32 func;
    s32 idx;

    obj = *(void **)((u8 *)entity + 0x38);
    state = *(void **)((u8 *)entity + 0x3C);
    applySpritePaletteVariant(entity, obj);
    if (checkActorViewBounds(obj, state) == 1) {
        sub_080C31E0((s32)entity, *(s32 *)((u8 *)entity + 0x24));
        return;
    }
    if (sub_08013558(obj, state, *(void **)((u8 *)state + 0x28)) != 0)
        spawnContactEffectOnHit(entity, *(void **)((u8 *)state + 0x28));
    uploadPendingSpriteGraphic(entity, *(void **)((u8 *)state + 0x28));
    if (*(u16 *)state & 1) {
        if (*(u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity + 0x1A) != 6) {
            updateActorWorldPosition(entity);
            *(u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity + 0x1B) = 0;
            handlerSlot = (u32 *)0x08671BDC;
            sub_080C31E8((u8 *)entity + 0x18, (u8 *)entity + 0x22, 6, *handlerSlot);
        }
    }
    if (updateObjectDisplayState(obj, state) == 0) {
        *(u32 *)((u8 *)entity + 0x14) = 0x0866E41C;
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
        stateByteBase = (u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity);
        *(u8 *)(stateByteBase + 0x19) = *(u8 *)(stateByteBase + 0x19) + 1;
        idx = (s32)(s16)(*(s16 *)((u8 *)entity + 0x22)) * 2;
        stateBytePtr = (u8 *)entity;
        stateBytePtr += 0x18;
        stateBytePtr += idx;
        funcIndexByte = *stateBytePtr;
        funcTable = *(u32 *)((u8 *)entity + 0x14);
        func = *(s32 *)((u32)(funcIndexByte * 4) + funcTable);
        sub_080C31E0((s32)entity, func);
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
    }
    sub_08013C8C(entity, obj);
}
