void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
s32 detectActorHit(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 _call_via_r1(s32, s32);
void startScriptStep(void *, void *, u32);

extern u32 gScriptCmdCallbackTable;
extern u32 gEffectStepScriptTable;

/* Actor step-script interpreter: applies the sprite palette, culls off-screen
 * actors, resolves hits and uploads graphics; when the step flag is set it
 * advances world position, runs the script command and dispatches the current
 * step handler, otherwise it refreshes the display and dispatches from the
 * default effect step table; finally syncs the sprite to world position. */
void updateEffectStepScript(void *actor) {
    void *sprite;
    void *motion;
    s32 handler;
    u8 *self = (u8*)actor;

    sprite = *(void **)(self + 0x38);
    motion = *(void **)(self + 0x3C);
    applySpritePaletteVariant(self, sprite);
    if (checkActorViewBounds(sprite, motion) == 1)
        return;

    if (detectActorHit(sprite, motion, *(void **)((u8 *)motion + 0x28)) != 0)
        spawnContactEffectOnHit(self, *(void **)((u8 *)motion + 0x28));
    uploadPendingSpriteGraphic(self, *(void **)((u8 *)motion + 0x28));

    if (*(u16 *)motion & 1) {
        u32 *scriptCmds;
        u8 *stepBase;
        u8 stepValue;
        s32 stepOffset;
        updateActorWorldPosition(self);
        {
            u8 *slot;
            slot = (u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor);
            *(u8 *)(slot + 0x19) = 0;
        }
        scriptCmds = &gScriptCmdCallbackTable;
        stepBase = (u8 *)actor + 0x18;
        startScriptStep(stepBase, (u8 *)actor + 0x22, *scriptCmds);
        {
            u8 *slot;
            slot = (u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor);
            *(u8 *)(slot + 0x19) = *(u8 *)(slot + 0x19) + 1;
        }
        stepOffset = (s32)(s16)(*(s16 *)((u8 *)actor + 0x22)) * 2;
        stepBase += stepOffset;
        stepValue = *stepBase;
        handler = *(s32 *)((u32)(stepValue * 4) + *(u32 *)((u8 *)actor + 0x14));
        _call_via_r1((s32)actor, handler);
        return;
    }

    if (updateObjectDisplayState(sprite, motion) == 0) {
        u8 *stepBase;
        u8 stepValue;
        s32 stepOffset;
        *(u32 *)((u8 *)actor + 0x14) = (u32)&gEffectStepScriptTable;
        *(u16 *)((u8 *)actor + 0x22) = *(u16 *)((u8 *)actor + 0x22) + 1;
        {
            u8 *slot;
            slot = (u8 *)((u32)(*(s16 *)((u8 *)actor + 0x22)) * 2 + (u32)actor);
            *(u8 *)(slot + 0x19) = *(u8 *)(slot + 0x19) + 1;
        }
        stepOffset = (s32)(s16)(*(s16 *)((u8 *)actor + 0x22)) * 2;
        stepBase = (u8 *)actor;
        stepBase += 0x18;
        stepBase += stepOffset;
        stepValue = *stepBase;
        _call_via_r1((s32)actor, *(s32 *)((u32)(stepValue * 4) + *(u32 *)((u8 *)actor + 0x14)));
        *(u16 *)((u8 *)actor + 0x22) = *(u16 *)((u8 *)actor + 0x22) - 1;
    }
    syncSpriteToWorldPosition(actor, sprite);
}
