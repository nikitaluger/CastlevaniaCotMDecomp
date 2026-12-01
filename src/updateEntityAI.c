extern void playSound(s32);
extern void stepAnimationTrack(s32, void *);
extern void moveObjectHorizontally(void *, s32, s32);
extern s32 detectActorHit(s32, void *, void *);
extern void spawnContactEffectOnHit(void *, void *);
extern void updateActorWorldPosition(void *);
extern s32 updateObjectDisplayState(s32, void *);
extern void applySpritePaletteVariant(void *, s32);
extern void syncSpriteToWorldPosition(void *, s32);
extern s32 checkActorViewBounds(s32, void *);
extern void uploadPendingSpriteGraphic(void *, void *);
extern void _call_via_r1(void *, void *);
extern void _call_via_r3(void *, void *, s32, void *);
extern void *gScriptEventCallbackTable;

/*
 * Per-entity AI update: drop the entity when it is outside the view bounds or
 * its script step is out of range; refresh its sprite, resolve hits and upload
 * pending graphics. On a hit, play the contact sound and start a script step,
 * then run the current step's handler and finish the entity's update.
 */
void updateEntityAI(u8 *entity) {
    s32 sprite = *(s32 *)(entity + 0x38);
    u8 *motion = *(u8 **)(entity + 0x3C);
    u8 *status = motion + 0x34;

    if (checkActorViewBounds(sprite, motion) == 1) {
        u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        u8 stepKind = (u8)(*(u8 *)(stepData + 0x1A) - 2);
        if (stepKind > 1) return;
    }
    applySpritePaletteVariant(entity, sprite);
    if (detectActorHit(sprite, motion, *(void **)(motion + 0x28)) != 0) {
        spawnContactEffectOnHit(entity, *(void **)(motion + 0x28));
    }
    uploadPendingSpriteGraphic(entity, *(void **)(motion + 0x28));
    if (*(u16 *)motion & 1) {
        u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        if (*(u8 *)(stepData + 0x1A) != 4) {
            updateActorWorldPosition(entity);
            playSound(0x86);
            {
                u8 *stepData2 = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
                u8 zero = 0;
                *(u8 *)(stepData2 + 0x1B) = zero;
                { void **scriptFn = &gScriptEventCallbackTable;
                  _call_via_r3(entity + 0x18, entity + 0x22, 4, *scriptFn); }
            }
        }
    }
    if (updateObjectDisplayState(sprite, motion) == 0) {
        *(void **)(entity + 0x14) = (void *)0x0866E450;
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) + 1;
        {
            u8 *stepData = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            stepData[0x19] = (u8)(stepData[0x19] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)(entity + 0x22)) * 2;
            u8 *stepTable = entity + 0x18;
            u8 stepByte = *(stepTable + stepOffset);
            void **handlerTable = *(void **)(entity + 0x14);
            void *handler = handlerTable[stepByte];
            _call_via_r1(entity, handler);
        }
        *(u16 *)(entity + 0x22) = *(u16 *)(entity + 0x22) - 1;
        if (*(u16 *)(entity + 0x02) & 0x8000) {
            return;
        }
        stepAnimationTrack(sprite, status);
        moveObjectHorizontally(motion, 0x180000, 0x180000);
    }
    syncSpriteToWorldPosition(entity, sprite);
}
