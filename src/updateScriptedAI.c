void applySpritePaletteVariant(void *, void *);
s32 checkActorViewBounds(void *, void *);
s32 detectActorHit(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void updateActorWorldPosition(void *);
s32 updateObjectDisplayState(void *, void *);
void sub_08013C8C(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void clearMotionSpriteOverride(void *, void *);
s32 _call_via_r1(s32, s32);
void invokeScriptStep(void *, void *, u32);

/* Extension hanging off the enemy component at +0x48 (target at +0x54). */
struct AIComponentExt { u8 _pad[0xC]; void *target; };

/* Runs one tick of a scripted AI behaviour: refreshes contact with the enemy's
 * target, then either runs an effect routine or dispatches the next behaviour
 * through the function table the entity holds at +0x14. */
void updateScriptedAI(u8 *self)
{
    u8 *parent;        /* entity +0x38 */
    u8 *enemy;         /* entity +0x3C */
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
        u32 *timerCallbacks;
        u8 *script;
        u8 behaviorId;
        u32 behaviorTable;
        s32 scriptOffset;
        updateActorWorldPosition(self);
        {
            u8 *stepBase;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = 0;
        }
        timerCallbacks = (u32 *)0x08671BB0;
        script = self + 0x18;
        invokeScriptStep(script, self + 0x22, *timerCallbacks);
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
            *(u32 *)(self + 0x14) = 0x0866DD3C;
            *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
            stepBase = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            *(u8 *)(stepBase + 0x19) = *(u8 *)(stepBase + 0x19) + 1;
            scriptOffset = (s32)(s16)(*(s16 *)(self + 0x22)) * 2;
            script = self + 0x18;
            script += scriptOffset;
            behaviorId = *script;
            behaviorTable = *(u32 *)(self + 0x14);
            _call_via_r1((s32)self, *(s32 *)((u32)(behaviorId * 4) + behaviorTable));
            *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
        } else {
            clearMotionSpriteOverride(enemy, ((struct AIComponentExt *)enemyExt)->target);
        }
        sub_08013C8C(self, parent);
    }
}
