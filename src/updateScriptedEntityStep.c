s32 detectActorHit(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 checkActorViewBounds(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void applySpritePaletteVariant(void *, void *);
void _call_via_r1(s32, void *);
void _call_via_r3(void *, void *, s32, void *);

/* Update a scripted entity each frame: copy work-state world coordinates onto
 * the entity, apply its sprite palette variant, set the mirror flag from the
 * sprite's OAM attributes, cull actors outside the view bounds, handle
 * contact-hit effects, advance the script step and run its command handler,
 * then copy the entity coordinates back onto the sprite. */
void updateScriptedEntityStep(void *entity) {
    void *sprite;
    void *work;
    u8 *stepAddr;
    u8 opcode;
    u32 commandTable;
    s32 commandHandler;
    s32 stepOffset;
    u16 flipX;

    sprite = *(void **)((u8 *)entity + 0x38);
    work = *(void **)((u8 *)entity + 0x3C);
    applySpritePaletteVariant(entity, sprite);
    *(u32 *)((u8 *)entity + 0x4C) = *(u32 *)((u8 *)work + 8);
    *(u32 *)((u8 *)entity + 0x5C) = *(u32 *)((u8 *)work + 0x0C);
    flipX = 0x10 & *(u16 *)((u8 *)sprite + 2);
    if (flipX != 0) {
        *(u8 *)((u8 *)entity + 0x6C) = 1;
    } else {
        *(u8 *)((u8 *)entity + 0x6C) = (s8)flipX;
    }
    if (checkActorViewBounds(sprite, work) == 1) {
        return;
    }
    if (detectActorHit(sprite, work, *(void **)((u8 *)work + 0x28)) != 0)
        spawnContactEffectOnHit(entity, *(void **)((u8 *)work + 0x28));
    uploadPendingSpriteGraphic(entity, *(void **)((u8 *)work + 0x28));
    if (*(u16 *)work & 1) {
        if (*(u8 *)(2 * (u32)(s16)*(u16 *)((u8 *)entity + 0x22) + (u32)entity + 0x1A) != 7) {
            updateActorWorldPosition(entity);
            *(u8 *)(2 * (u32)(s16)*(u16 *)((u8 *)entity + 0x22) + (u32)entity + 0x1B) = 0;
            {
                u32 *callbackPtr = (u32 *)SCRIPT_EVENT_CALLBACK_TABLE;
                _call_via_r3((u8 *)entity + 0x18, (u8 *)entity + 0x22, 7, *callbackPtr);
            }
        }
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)((u8 *)entity + 0x14) = gScriptCommandTable;
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) + 1;
        stepAddr = (u8 *)(2 * (u32)(s16)*(u16 *)((u8 *)entity + 0x22) + (u32)entity);
        *(u8 *)(stepAddr + 0x19) = *(u8 *)(stepAddr + 0x19) + 1;
        stepOffset = (s32)(s16)*(u16 *)((u8 *)entity + 0x22) * 2;
        {
            u8 *scriptBase = (u8 *)entity;
            scriptBase += 0x18;
            scriptBase += stepOffset;
            opcode = *scriptBase;
        }
        commandTable = *(u32 *)((u8 *)entity + 0x14);
        commandHandler = *(s32 *)((u32)(opcode * 4) + commandTable);
        _call_via_r1((s32)entity, commandHandler);
        *(u16 *)((u8 *)entity + 0x22) = *(u16 *)((u8 *)entity + 0x22) - 1;
    }
    syncSpriteToWorldPosition(entity, sprite);
}
