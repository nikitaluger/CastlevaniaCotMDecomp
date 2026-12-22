void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
s32 sub_08013558(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void sub_08013C8C(void *, void *);
s32 sub_080C31E0(s32, s32);
void invokeScriptStep(void *, void *, u32);

/* Update weapon hitbox script step: sync palette, check bounds/hits,
 * advance the hitbox script state machine via callback tables, and
 * keep the owner's world position mirrored into the hitbox data. */
void updateWeaponHitboxScriptStep(void *self) {
    void *owner;
    void *hitbox;
    s32 callback;

    owner = *(void **)((u8 *)self + 0x38);
    hitbox = *(void **)((u8 *)self + 0x3C);

    applySpritePaletteVariant(self, owner);

    if (checkActorViewBounds(owner, hitbox) == 1) {
        callback = *(s32 *)((u8 *)self + 0x24);
        sub_080C31E0((s32)self, callback);
    } else {
        if (sub_08013558(owner, hitbox, *(void **)((u8 *)hitbox + 0x28)) != 0) {
            spawnContactEffectOnHit(self, *(void **)((u8 *)hitbox + 0x28));
        }
        uploadPendingSpriteGraphic(self, *(void **)((u8 *)hitbox + 0x28));

        if (*(u16 *)hitbox & 1) {
            u32 *timerArgTable;
            u8 *scriptSlots;
            u8 slotValue;
            u32 callbackTableAddr;
            s32 slotOffset;

            updateActorWorldPosition(self);

            {
                u8 *slotPtr;
                slotPtr = (u8 *)((u32)(*(s16 *)((u8 *)self + 0x22)) * 2 + (u32)self);
                *(u8 *)(slotPtr + 0x19) = 0;
            }

            timerArgTable = (u32 *)0x08671BB0;
            scriptSlots = (u8 *)self + 0x18;
            invokeScriptStep(scriptSlots, (u8 *)self + 0x22, *timerArgTable);

            {
                u8 *slotPtr;
                slotPtr = (u8 *)((u32)(*(s16 *)((u8 *)self + 0x22)) * 2 + (u32)self);
                *(u8 *)(slotPtr + 0x19) = *(u8 *)(slotPtr + 0x19) + 1;
            }

            slotOffset = (s32)(s16)(*(s16 *)((u8 *)self + 0x22)) * 2;
            scriptSlots += slotOffset;
            slotValue = *scriptSlots;
            callbackTableAddr = *(u32 *)((u8 *)self + 0x14);
            callback = *(s32 *)((u32)(slotValue * 4) + callbackTableAddr);
            sub_080C31E0((s32)self, callback);
        } else {
            if (updateObjectDisplayState(owner, hitbox) == 0) {
                u8 *scriptSlots2;
                u8 slotValue2;
                u32 callbackTableAddr2;
                s32 slotOffset2;

                *(u32 *)((u8 *)self + 0x14) = 0x0866DFC4;
                *(u16 *)((u8 *)self + 0x22) = *(u16 *)((u8 *)self + 0x22) + 1;

                {
                    u8 *slotPtr;
                    slotPtr = (u8 *)((u32)(*(s16 *)((u8 *)self + 0x22)) * 2 + (u32)self);
                    *(u8 *)(slotPtr + 0x19) = *(u8 *)(slotPtr + 0x19) + 1;
                }

                slotOffset2 = (s32)(s16)(*(s16 *)((u8 *)self + 0x22)) * 2;
                scriptSlots2 = (u8 *)self + 0x18;
                scriptSlots2 += slotOffset2;
                slotValue2 = *scriptSlots2;
                callbackTableAddr2 = *(u32 *)((u8 *)self + 0x14);
                sub_080C31E0((s32)self, *(s32 *)((u32)(slotValue2 * 4) + callbackTableAddr2));
                *(u16 *)((u8 *)self + 0x22) = *(u16 *)((u8 *)self + 0x22) - 1;
            }
            sub_08013C8C(self, owner);
        }
    }
}
