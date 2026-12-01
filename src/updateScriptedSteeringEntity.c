extern void applySpritePaletteVariant(void *, s32);
extern s32 checkActorViewBounds(s32, void *);
extern s32 detectActorHit(s32, void *, void *);
extern void spawnContactEffectOnHit(void *, void *);
extern void uploadPendingSpriteGraphic(void *, void *);
extern void updateActorWorldPosition(void *);
extern s32 updateObjectDisplayState(s32, void *);
extern void syncSpriteToWorldPosition(void *, s32);
extern void _call_via_r1(void *, void *);
extern void _call_via_r3(void *, void *, s32, void *);
extern void *gScriptEventCallbackTable;

/* Main update for a scripted steering entity: refresh its sprite/owner state,
 * run the one-time contact/spawn step when flagged, dispatch the current
 * script opcode's callback, then advance the step and sync the sprite. */
void updateScriptedSteeringEntity(u8 *entity) {
    s32 owner = *(s32 *)(entity + 0x38);
    u8 *params = *(u8 **)(entity + 0x3C);

    applySpritePaletteVariant(entity, owner);
    if (checkActorViewBounds(owner, params) == 1) {
        _call_via_r1(entity, *(void **)(entity + 0x24));
        return;
    }
    if (detectActorHit(owner, params, *(void **)(params + 0x28)) != 0) {
        u8 *stepPtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        u8 zeroByte = 0;
        *(u8 *)(stepPtr + 0x1B) = zeroByte;
        { void **actionTable = &gScriptEventCallbackTable;
          _call_via_r3(entity + 0x18, entity + 0x22, 3, *actionTable); }
        spawnContactEffectOnHit(entity, *(void **)(params + 0x28));
    }
    uploadPendingSpriteGraphic(entity, *(void **)(params + 0x28));
    if (*(u16 *)params & 1) {
        u8 *stepBase = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        if (*(u8 *)(stepBase + 0x1A) != 2) {
            updateActorWorldPosition(entity);
            {
                u8 *status = *(u8 **)(params + 0x28);
                u8 zeroByte = 0;
                *(status + 1) = zeroByte;
                {
                    u8 *stepPtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
                    *(u8 *)(stepPtr + 0x1B) = zeroByte;
                }
                { void **actionTable = &gScriptEventCallbackTable;
                  _call_via_r3(entity + 0x18, entity + 0x22, 2, *actionTable); }
            }
        }
    }
    if (updateObjectDisplayState(owner, params) == 0) {
        /* Per-entity Thumb step-handler table at 0x0866E904. */
        *(void **)(entity + 0x14) = (void *)0x0866E904;
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
        {
            u8 *stepPtr = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            stepPtr[0x19] = (u8)(stepPtr[0x19] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)(entity + 0x22)) * 2;
            u8 *stepBase = entity + 0x18;
            u8 stepId = *(stepBase + stepOffset);
            void **callbackTable = *(void **)(entity + 0x14);
            void *callback = callbackTable[stepId];
            _call_via_r1(entity, callback);
        }
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
    }
    syncSpriteToWorldPosition(entity, owner);
}
