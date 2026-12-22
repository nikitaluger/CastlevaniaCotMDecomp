/* Spawn-time setup for an entity: allocate its motion object and sprite view,
 * seed the sprite index from the global counter and clear the first animation
 * frame slot, run the first animation command, then dispatch the callback
 * chosen by the animation state. */
s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void invokeScriptStep(void *, void *, s32);
void sub_080C31E0(void *, s32);

struct S_02025FF0 {
    u8 _0x000[0x18C2];
    u16 spriteIndex;
};
extern struct S_02025FF0 gMainWorkspace;

extern u32 gScriptCallbackTable[];

/**
 * Spawn-time setup for a scripted entity: allocates its work slot and sprite object, seeds the sprite
 * index from the global counter and clears the current script step's repeat counter, then starts the
 * first script command and dispatches the handler for the current step. If either allocation fails it
 * falls back to the entity's pending update callback or the failed-spawn cleanup.
 */
void initScriptedEntityVariant8394C(void *entity)
{
    u8 *self = (u8 *)entity;
    void *sprite;

    if (allocWorkSlot(entity, 0, 0x68, 3) == 0)
    {
        sub_080C31E0(entity, *(s32 *)(self + 0x24));
        return;
    }

    sprite = allocSpriteObject();
    if (sprite == 0)
    {
        cleanupFailedEffectSpawn(entity);
        return;
    }

    *(void **)(self + 0x38) = sprite;
    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000004;
    {
        u16 spriteIndex = gMainWorkspace.spriteIndex;
        u32 zero = 0;
        *(u16 *)sprite = spriteIndex;

        {
            s32 stepIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + stepIndex * 2 + 0x19) = zero;
        }
    }

    {
        const u32 *cmdTable = (const u32 *)0x08671BB0;
        void *stepEntry = self + 0x18;
        invokeScriptStep(stepEntry, self + 0x22, *cmdTable);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        stepEntry = (u8 *)stepEntry + *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)stepEntry * 4));
    }
}
