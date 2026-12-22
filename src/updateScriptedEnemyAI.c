void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
s32 detectActorHit(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void clearMotionSpriteOverride(void *, void *);
s32 _call_via_r1(s32, s32);
void invokeScriptStep(void *, void *, u32);

/* Extension hanging off the enemy's work state at +0x48 (tracker at +0x4C). */
struct AIComponentExt { u8 unk0[4]; void *target; };

/* Runs one tick of the scripted enemy AI: refreshes the sprite/target links
 * and contact hit, then dispatches the current script opcode through the
 * handler table at +0x14 (running the timer callback first when the special
 * flag is set) and syncs the sprite's world position. */
void updateScriptedEnemyAI(u8 *self) {
    u8 *parent;        /* entity +0x38: sprite */
    u8 *enemy;         /* entity +0x3C: work state */
    u8 *enemyExt;      /* enemy +0x48 */
    s32 behaviorFunc;

    parent = *(u8 **)(self + 0x38);
    enemy = *(u8 **)(self + 0x3C);
    enemyExt = enemy + 0x48;
    applySpritePaletteVariant(self, parent);
    if (checkActorViewBounds(parent, enemy) == 1) {
        return;
    }
    if (detectActorHit(parent, enemy, *(void **)(enemy + 0x28)) != 0)
        spawnContactEffectOnHit(self, *(void **)(enemy + 0x28));
    uploadPendingSpriteGraphic(self, *(void **)(enemy + 0x28));
    uploadPendingSpriteGraphic(self, ((struct AIComponentExt *)enemyExt)->target);
    if (*(u16 *)enemy & 1) {
        u32 *callbackSlot;
        u8 *script;
        u8 behaviorId;
        u32 behaviorTable;
        s32 scriptOffset;
        {
            u8 *tracker = (u8 *)((struct AIComponentExt *)enemyExt)->target;
            u8 zero = 0;
            *(u8 *)(tracker + 1) = zero;
        }
        updateActorWorldPosition(self);
        {
            u8 *stepBase;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = 0;
        }
        callbackSlot = (u32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
        script = self + 0x18;
        invokeScriptStep(script, self + 0x22, *callbackSlot);
        {
            u8 *stepBase;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = *(u8 *)(stepBase + 0x19) + 1;
        }
        scriptOffset = (s32)(s16)(*(s16 *)(self + 0x22)) * 2;
        script += scriptOffset;
        behaviorId = *script;
        behaviorTable = *(u32 *)(self + 0x14);
        behaviorFunc = *(s32 *)((u32)(behaviorId * 4) + behaviorTable);
        _call_via_r1((s32)self, behaviorFunc);
    } else {
        if (updateObjectDisplayState(parent, enemy) == 0) {
            u8 *stepBase;
            u8 *script;
            u8 behaviorId;
            u32 behaviorTable;
            s32 scriptOffset;
            *(u32 *)(self + 0x14) = (u32)SCRIPTED_AI_HANDLER_TABLE;
            *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = *(u8 *)(stepBase + 0x19) + 1;
            scriptOffset = (s32)(s16)(*(s16 *)(self + 0x22)) * 2;
            script = self;
            script += 0x18;
            script += scriptOffset;
            behaviorId = *script;
            behaviorTable = *(u32 *)(self + 0x14);
            _call_via_r1((s32)self, *(s32 *)((u32)(behaviorId * 4) + behaviorTable));
            *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
        } else {
            clearMotionSpriteOverride(enemy, ((struct AIComponentExt *)enemyExt)->target);
        }
        syncSpriteToWorldPosition(self, parent);
    }
}
