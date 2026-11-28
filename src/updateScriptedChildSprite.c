/* Step-handler table installed at object+0x14, indexed by the step opcode. */
#define SCRIPT_OBJECT_STEP_TABLE 0x0866DB68

void stepAnimationTrack(void *, void *);
void moveObjectHorizontally(void *, u32, u32);
s32 detectActorHit(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void applySpritePaletteVariant(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 checkActorViewBounds(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
s32 _call_via_r1(s32, s32);
void _call_via_r3(void *, void *, u32, u32);

/*
 * Updates an entity's child scripted object each frame: hides it when out of
 * view, checks actor hits and pending sprites, applies a flip request, then
 * advances the step script and dispatches its current step handler.
 */
void updateScriptedChildSprite(void *obj) {
    void *sprite;
    void *owner;
    void *ownerWork;
    void *ownerStatus;
    u8 *stepData;
    u32 *scriptTable;
    u8 *stepBase;
    u8 stepByte;
    u32 handlerTable;
    s32 handler;
    s32 stepOffset;

    sprite = *(void **)((u8 *)obj + 0x38);
    owner = *(void **)((u8 *)obj + 0x3C);
    ownerWork = (u8 *)owner + 0x34;
    ownerStatus = (u8 *)owner + 0x48;
    if (checkActorViewBounds(sprite, owner) == 1) {
        *(u16 *)((u8 *)ownerStatus + 0x08) = 0;
        return;
    }
    applySpritePaletteVariant(obj, sprite);
    if (detectActorHit(sprite, owner, *(void **)((u8 *)owner + 0x28)) != 0)
        spawnContactEffectOnHit(obj, *(void **)((u8 *)owner + 0x28));
    uploadPendingSpriteGraphic(obj, *(void **)((u8 *)owner + 0x28));
    if (*(u16 *)owner & 1) {
        if (*(u8 *)((u32)(*(s16 *)((u8 *)obj + 0x22)) * 2 + (u32)obj + 0x1A) != 2) {
            updateActorWorldPosition(obj);
            *(u8 *)((u32)(*(s16 *)((u8 *)obj + 0x22)) * 2 + (u32)obj + 0x1B) = 0;
            scriptTable = (u32 *)SCRIPT_EVENT_CALLBACK_TABLE;
            _call_via_r3((u8 *)obj + 0x18, (u8 *)obj + 0x22, 2, *scriptTable);
        }
    }
    if (updateObjectDisplayState(sprite, owner) == 0) {
        *(u32 *)((u8 *)obj + 0x14) = SCRIPT_OBJECT_STEP_TABLE;
        *(u16 *)((u8 *)obj + 0x22) = *(u16 *)((u8 *)obj + 0x22) + 1;
        stepBase = (u8 *)((u32)(*(s16 *)((u8 *)obj + 0x22)) * 2 + (u32)obj);
        *(u8 *)(stepBase + 0x19) = *(u8 *)(stepBase + 0x19) + 1;
        stepOffset = (s32)(s16)(*(s16 *)((u8 *)obj + 0x22)) * 2;
        stepData = (u8 *)obj;
        stepData += 0x18;
        stepData += stepOffset;
        stepByte = *stepData;
        handlerTable = *(u32 *)((u8 *)obj + 0x14);
        handler = *(s32 *)((u32)(stepByte * 4) + handlerTable);
        _call_via_r1((s32)obj, handler);
        *(u16 *)((u8 *)obj + 0x22) = *(u16 *)((u8 *)obj + 0x22) - 1;
        if (*(u16 *)((u8 *)obj + 2) & 0x8000) {
            return;
        }
        stepAnimationTrack(sprite, ownerWork);
        moveObjectHorizontally(owner, 0x80000, 0x80000);
    }
    syncSpriteToWorldPosition(obj, sprite);
}
