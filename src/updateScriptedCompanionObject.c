void stepAnimationTrack(void *, void *);
void executeMoveCommand(void *, u32, u32);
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
extern u32 gScriptEventCallbackTable;
extern u32 gCompanionActionHandlers;

/* One frame for a scripted companion: leave through its pending callback when
 * the camera loses it, apply contact hits and a flagged position refresh, then
 * dispatch the current script step from gCompanionActionHandlers and advance
 * animation/motion before syncing the sprite to the camera. */
void updateScriptedCompanionObject(void *obj) {
    void *sprite;
    void *work;
    void *animTrack;
    void *control;
    u8 *stepEntry;
    u32 *eventCallbacks;
    u8 *stepData;
    u8 opcode;
    u32 handlerTable;
    s32 handler;
    s32 stepOffset;

    sprite = *(void **)((u8 *)obj + 0x38);
    work = *(void **)((u8 *)obj + 0x3C);
    animTrack = (u8 *)work + 0x34;
    control = (u8 *)work + 0x48;
    if (checkActorViewBounds(sprite, work) == 1) {
        _call_via_r1((s32)obj, *(s32 *)((u8 *)obj + 0x24));
        return;
    }
    applySpritePaletteVariant(obj, sprite);
    if (detectActorHit(sprite, work, *(void **)((u8 *)work + 0x28)) != 0)
        spawnContactEffectOnHit(obj, *(void **)((u8 *)work + 0x28));
    uploadPendingSpriteGraphic(obj, *(void **)((u8 *)work + 0x28));
    if (*(u16 *)work & 1) {
        if (*(u8 *)((u32)(*(s16 *)((u8 *)obj + 0x22)) * 2 + (u32)obj + 0x1A) != 2) {
            updateActorWorldPosition(obj);
            *(u8 *)((u32)(*(s16 *)((u8 *)obj + 0x22)) * 2 + (u32)obj + 0x1B) = 0;
            eventCallbacks = &gScriptEventCallbackTable;
            _call_via_r3((u8 *)obj + 0x18, (u8 *)obj + 0x22, 2, *eventCallbacks);
        }
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)((u8 *)obj + 0x14) = (u32)&gCompanionActionHandlers;
        *(u16 *)((u8 *)obj + 0x22) = *(u16 *)((u8 *)obj + 0x22) + 1;
        stepEntry = (u8 *)((u32)(*(s16 *)((u8 *)obj + 0x22)) * 2 + (u32)obj);
        *(u8 *)(stepEntry + 0x19) = *(u8 *)(stepEntry + 0x19) + 1;
        stepOffset = (s32)(s16)(*(s16 *)((u8 *)obj + 0x22)) * 2;
        stepData = (u8 *)obj;
        stepData += 0x18;
        stepData += stepOffset;
        opcode = *stepData;
        handlerTable = *(u32 *)((u8 *)obj + 0x14);
        handler = *(s32 *)((u32)(opcode * 4) + handlerTable);
        _call_via_r1((s32)obj, handler);
        *(u16 *)((u8 *)obj + 0x22) = *(u16 *)((u8 *)obj + 0x22) - 1;
        if (*(u16 *)((u8 *)obj + 2) & 0x8000) {
            return;
        }
        stepAnimationTrack(sprite, animTrack);
        executeMoveCommand(work, *(u32 *)((u8 *)control + 0x04), 0);
    }
    syncSpriteToWorldPosition(obj, sprite);
}
