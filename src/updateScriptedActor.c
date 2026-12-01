extern void stepAnimationTrack(s32, void *);
extern void advanceMotion(void *, s32);
extern s32 detectActorHit(s32, void *, void *);
extern void spawnContactEffectOnHit(void *, void *);
extern void updateActorWorldPosition(void *);
extern s32 updateObjectDisplayState(s32, void *);
extern void applySpritePaletteVariant(void *, s32);
extern void syncSpriteToWorldPosition(void *, s32);
extern s32 checkActorViewBounds(s32, void *);
extern void uploadPendingSpriteGraphic(void *, void *);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E8(void *, void *, s32, void *);
extern void *gScriptEventCallbackTable;

/* Runs one tick of a scripted entity: checks the view bounds, applies the
 * sprite variant and hit/upload work, performs a flagged one-time step action,
 * dispatches the current script step, then syncs the sprite to the world. */
void updateScriptedActor(u8 *self) {
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *workState = *(u8 **)(self + 0x3C);
    u8 *animState = workState + 0x34;

    if (checkActorViewBounds(sprite, workState) == 1) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }
    applySpritePaletteVariant(self, sprite);
    if (detectActorHit(sprite, workState, *(void **)(workState + 0x28)) != 0) {
        spawnContactEffectOnHit(self, *(void **)(workState + 0x28));
    }
    uploadPendingSpriteGraphic(self, *(void **)(workState + 0x28));
    if (*(u16 *)workState & 1) {
        u8 *stepEntry = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
        if (*(u8 *)(stepEntry + 0x1A) != 2) {
            updateActorWorldPosition(self);
            {
                u8 *q = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
                u8 zero = 0;
                *(u8 *)(q + 0x1B) = zero;
                { void **actionTable = &gScriptEventCallbackTable;
                  sub_080C31E8(self + 0x18, self + 0x22, 2, *actionTable); }
            }
        }
    }
    if (updateObjectDisplayState(sprite, workState) == 0) {
        *(void **)(self + 0x14) = (void *)0x0866DA30;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        {
            u8 *q = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            q[0x19] = (u8)(q[0x19] + 1);
        }
        {
            s32 stepOffset = (*(s16 *)(self + 0x22)) * 2;
            u8 *stepBase = self + 0x18;
            u8 stepId = *(stepBase + stepOffset);
            void **callbackTable = *(void **)(self + 0x14);
            void *callback = callbackTable[stepId];
            sub_080C31E0(self, callback);
        }
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
        if (*(u16 *)(self + 0x02) & 0x8000) {
            return;
        }
        stepAnimationTrack(sprite, animState);
        advanceMotion(workState, 0);
    }
    syncSpriteToWorldPosition(self, sprite);
}
