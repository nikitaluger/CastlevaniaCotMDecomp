s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void invokeScriptStep(void *, void *, s32);
void sub_080C31E0(void *, s32);

struct S_02025FF0 {
    u8 _0x000[0x18C2];
    u16 w;
};
extern struct S_02025FF0 gMainWorkspace;

extern u32 gScriptCallbackTable[];

/**
 * Spawn-time setup for a scripted entity: allocates its work slot and sprite object, seeds the sprite
 * index from the global counter and clears the animation-frame slot, then starts the first script
 * command and dispatches to its handler. On allocation failure it runs the entity's pending update
 * callback (or cleans up the failed spawn) instead.
 */
void initScriptedEntity(void *entity)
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
    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000005;
    {
        u16 w = gMainWorkspace.w;
        u32 zero = 0;
        *(u16 *)sprite = w;

        {
            s32 animIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + animIndex * 2 + 0x19) = zero;
        }
    }

    {
        const u32 *lit = (const u32 *)0x08671BB0;
        void *r4 = self + 0x18;
        invokeScriptStep(r4, self + 0x22, *lit);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        r4 = (u8 *)r4 + *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)r4 * 4));
    }
}
