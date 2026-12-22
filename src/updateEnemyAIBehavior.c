void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void clearMotionSpriteOverride(void *, void *);
s32 detectActorHit(void *, void *, void *);
void syncSpriteToWorldPosition(void *, void *);
s32 _call_via_r1(s32, s32);
void invokeScriptStep(void *, void *, u32);

/* Extension hung off the enemy component at +0x48 (target at +0x4C). */
struct AIComponentExt { u8 unk0[4]; void *target; };

/* Runs one tick of a scripted enemy AI behaviour: refresh contact with the
 * target, spawn a pending hit effect, then dispatch the next behaviour step
 * out of the handler table the entity keeps at +0x14. */
void updateEnemyAIBehavior(u8 *self) {
    u8 *parent;        /* owning entity, self+0x38 */
    u8 *enemy;         /* enemy state, self+0x3C */
    u8 *enemyExt;      /* behaviour extension, enemy+0x48 */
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
        u32 *effectRoutine;
        u8 *script;
        u8 behaviorId;
        u32 behaviorTable;
        s32 scriptOffset;
        {
            u8 *target = (u8 *)((struct AIComponentExt *)enemyExt)->target;
            u8 zero = 0;
            *(u8 *)(target + 1) = zero;
        }
        updateActorWorldPosition(self);
        {
            u8 *stepBase;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = 0;
        }
        effectRoutine = (u32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
        script = self + 0x18;
        invokeScriptStep(script, self + 0x22, *effectRoutine);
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
            *(u32 *)(self + 0x14) = (u32)ENEMY_AI_BEHAVIOR_TABLE;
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
