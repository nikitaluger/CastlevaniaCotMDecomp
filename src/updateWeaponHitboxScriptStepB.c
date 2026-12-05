void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
s32 sub_08013558(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void sub_08013C8C(void *, void *);
s32 sub_080C31E0(s32, s32);
void startScriptStep(void *, void *, u32);

extern u32 gScriptCmdCallbackTable;
extern u32 D_0866E238;

/* Update weapon hitbox script step (variant): sync palette, check bounds,
 * handle hits/effects, advance script callbacks, and mirror owner position. */
void updateWeaponHitboxScriptStepB(void *entity) {
    void *owner;
    void *hitbox;
    u8 *self = (u8 *)entity;

    owner = *(void **)(self + 0x38);
    hitbox = *(void **)(self + 0x3C);

    applySpritePaletteVariant(entity, owner);
    if (checkActorViewBounds(owner, hitbox) == 1) {
        sub_080C31E0((s32)entity, *(s32 *)(self + 0x24));
        return;
    }

    if (sub_08013558(owner, hitbox, *(void **)((u8 *)hitbox + 0x28)) != 0) {
        spawnContactEffectOnHit(entity, *(void **)((u8 *)hitbox + 0x28));
    }
    uploadPendingSpriteGraphic(entity, *(void **)((u8 *)hitbox + 0x28));

    if (*(u16 *)hitbox & 1) {
        u32 *timerArgTable;
        u8 *scriptSlots;
        u8 slotValue;
        s32 slotOffset;

        updateActorWorldPosition(entity);

        {
            u8 *slotPtr;
            slotPtr = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(slotPtr + 0x19) = 0;
        }

        timerArgTable = &gScriptCmdCallbackTable;
        scriptSlots = self + 0x18;
        startScriptStep(scriptSlots, self + 0x22, *timerArgTable);

        {
            u8 *slotPtr;
            slotPtr = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(slotPtr + 0x19) = *(u8 *)(slotPtr + 0x19) + 1;
        }

        slotOffset = (s32)(s16)(*(s16 *)(self + 0x22)) * 2;
        scriptSlots += slotOffset;
        slotValue = *scriptSlots;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(slotValue * 4) + *(u32 *)(self + 0x14)));
        return;
    }

    if (updateObjectDisplayState(owner, hitbox) == 0) {
        u8 *scriptSlots2;
        u8 slotValue2;
        s32 slotOffset2;

        *(u32 *)(self + 0x14) = (u32)&D_0866E238;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;

        {
            u8 *slotPtr;
            slotPtr = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(slotPtr + 0x19) = *(u8 *)(slotPtr + 0x19) + 1;
        }

        slotOffset2 = (s32)(s16)(*(s16 *)(self + 0x22)) * 2;
        scriptSlots2 = self + 0x18;
        scriptSlots2 += slotOffset2;
        slotValue2 = *scriptSlots2;
        sub_080C31E0((s32)entity, *(s32 *)((u32)(slotValue2 * 4) + *(u32 *)(self + 0x14)));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    sub_08013C8C(entity, owner);
}
