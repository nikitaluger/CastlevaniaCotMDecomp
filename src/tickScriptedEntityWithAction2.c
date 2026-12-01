void stepAnimationTrack(void *, void *);
void advanceMotion(void *, u32);
s32 sub_08013558(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void applySpritePaletteVariant(void *, void *);
void sub_08013C8C(void *, void *);
s32 checkActorViewBounds(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
s32 sub_080C31E0(s32, s32);
void sub_080C31E8(void *, void *, u32, u32);

/* Runs one tick of a scripted entity: refreshes its owner/target state, does
 * a one-time action when flagged, then dispatches the current script step. */
/* Runs one tick of a scripted entity: validates bounds, applies hit/contact effects, updates display, then dispatches the current script step callback. */ void tickScriptedEntityWithAction2(void *entity)
{
    void *ownerObj;
    void *actorObj;
    void *animStatePtr;
    u8 *stepStatePtr;
    u32 *actionTablePtr;
    u8 *stepBytePtr;
    u8 stepIdVal;
    u32 scriptCallbackTable;
    s32 callbackFunc;
    s32 stepOffsetVal;

    ownerObj = *(void **)((u8 *)entity + 0x38);
    actorObj = *(void **)((u8 *)entity + 0x3C);
    animStatePtr = (u8 *)actorObj + 0x34;
    if (checkActorViewBounds(ownerObj, actorObj) == 1) {
        return;
    }
    applySpritePaletteVariant(entity, ownerObj);
    if (sub_08013558(ownerObj, actorObj, *(void **)((u8 *)actorObj + 0x28)) != 0)
        spawnContactEffectOnHit(entity, *(void **)((u8 *)actorObj + 0x28));
    uploadPendingSpriteGraphic(entity, *(void **)((u8 *)actorObj + 0x28));
    if (*(u16 *)actorObj & 1) {
        if (*(u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity + 0x1A) != 2) {
            updateActorWorldPosition(entity);
            *(u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity + 0x1B) = 0;
            actionTablePtr = (u32 *)0x08671BDC;
            sub_080C31E8((u8 *)entity + 0x18, (u8 *)entity + 0x22, 2, *actionTablePtr);
        }
    }
    if (updateObjectDisplayState(ownerObj, actorObj) == 0) {
        /* 0x0866E8A8 is this entity's script-step callback table. */
        *(u32 *)((u8 *)entity + 0x14) = 0x0866E8A8;
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
        stepStatePtr = (u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity);
        *(u8 *)(stepStatePtr + 0x19) = *(u8 *)(stepStatePtr + 0x19) + 1;
        stepOffsetVal = (s32)(s16)(*(s16 *)((u8 *)entity + 0x22)) * 2;
        stepBytePtr = (u8 *)entity;
        stepBytePtr += 0x18;
        stepBytePtr += stepOffsetVal;
        stepIdVal = *stepBytePtr;
        scriptCallbackTable = *(u32 *)((u8 *)entity + 0x14);
        callbackFunc = *(s32 *)((u32)(stepIdVal * 4) + scriptCallbackTable);
        sub_080C31E0((s32)entity, callbackFunc);
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
        if (*(u16 *)((u8 *)entity + 2) & 0x8000) {
            return;
        }
        stepAnimationTrack(ownerObj, animStatePtr);
        advanceMotion(actorObj, 0);
    }
    sub_08013C8C(entity, ownerObj);
}
