void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
s32 sub_08013558(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void sub_0803B1F4(void *, void *, void *);
void updateActorWorldPosition(void *);
void sub_0803B1A4(void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_0803B1B4(void *, void *);
s32 sub_080C31E0(s32, s32);
void invokeScriptStep(void *, void *, u32);

/* Runs one tick of a scripted AI behaviour: refreshes contact with the enemy's
 * target, then either runs an effect routine or dispatches the next behaviour
 * through the function table the entity holds at +0x14. */
/* Runs one tick of a scripted AI behaviour with the extended graphic-frame component, dispatching the next behaviour from the entity's 0x0866DE24 behavior table. */ void updateScriptedAIEx3(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *parent;        /* entity +0x38 */
    u8 *enemy;         /* entity +0x3C */
    u8 *enemyExt;      /* enemy +0x54 */
    s32 behaviorFunc;

    parent = *(u8 **)(self + 0x38);
    enemy = *(u8 **)(self + 0x3C);
    applySpritePaletteVariant(self, parent);
    if (checkActorViewBounds(parent, enemy) == 1) {
        return;
    }
    if (sub_08013558(parent, enemy, *(void **)(enemy + 0x28)) != 0)
        spawnContactEffectOnHit(self, *(void **)(enemy + 0x28));
    enemyExt = enemy + 0x54;
    sub_0803B1F4(self, enemy, enemyExt);
    if (*(u16 *)enemy & 1) {
        u32 *effectRoutine;
        u8 *script;
        u8 behaviorId;
        u32 behaviorTable;
        s32 scriptOffset;
        updateActorWorldPosition(self);
        sub_0803B1A4(enemyExt);
        {
            u8 *stepBase;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = 0;
        }
        effectRoutine = (u32 *)0x08671BB0;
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
        sub_080C31E0((s32)self, behaviorFunc);
    } else {
        if (updateObjectDisplayState(parent, enemy) == 0) {
            u8 *script;
            u8 behaviorId;
            u32 behaviorTable;
            s32 scriptOffset;
            *(u32 *)(self + 0x14) = 0x0866DE24;
            *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
            {
                u8 *stepBase;
                stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
                *(u8 *)(stepBase + 0x19) = *(u8 *)(stepBase + 0x19) + 1;
            }
            scriptOffset = (s32)(s16)(*(s16 *)(self + 0x22)) * 2;
            script = self;
            script += 0x18;
            script += scriptOffset;
            behaviorId = *script;
            behaviorTable = *(u32 *)(self + 0x14);
            sub_080C31E0((s32)self, *(s32 *)((u32)(behaviorId * 4) + behaviorTable));
            *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
        } else {
            sub_0803B1B4(enemy, enemyExt);
        }
        syncSpriteToWorldPosition(self, parent);
    }
}
