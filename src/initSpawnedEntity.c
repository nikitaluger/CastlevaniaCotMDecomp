/* Spawn-time setup for an entity: allocate its motion object and sprite view,
 * seed the sprite index from the global counter and clear the first animation
 * frame slot, run the first animation command, then dispatch the callback
 * chosen by the animation state. */
s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void dispatchActorCallback(void *);
void invokeScriptStep(void *, void *, s32);
void sub_080C31E0(void *, s32);

struct S_02025FF0 {
    u8 _0x000[0x18C2];
    u16 spriteIndex;
};
extern struct S_02025FF0 gMainWorkspace;

/**
 * Spawn-time setup for an entity: allocates its work slot and sprite object, seeds the sprite index
 * from the global counter, clears the first animation frame slot, runs the first animation command and
 * dispatches the callback selected by the animation state.
 */
void initSpawnedEntity(void *entity)
{
    u8 *actor = (u8 *)entity;
    void *sprite;

    if (allocWorkSlot(entity, 0, 0x38, 3) == 0)
    {
        sub_080C31E0(entity, *(s32 *)(actor + 0x24));
        return;
    }

    sprite = allocSpriteObject();
    if (sprite == 0)
    {
        dispatchActorCallback(entity);
        return;
    }

    *(void **)(actor + 0x38) = sprite;
    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000001;
    {
        u16 spriteIndex = gMainWorkspace.spriteIndex;
        u32 frame = 0;
        *(u16 *)sprite = spriteIndex;

        {
            s32 animSlot = *(s16 *)(actor + 0x22);
            *(u8 *)(actor + animSlot * 2 + 0x19) = frame;
        }
    }

    {
        const u32 *animTable = (const u32 *)0x08671BB0;
        void *animFrame = actor + 0x18;
        invokeScriptStep(animFrame, actor + 0x22, *animTable);
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19) += 1;
        animFrame = (u8 *)animFrame + *(s16 *)(actor + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(actor + 0x14) + *(u8 *)animFrame * 4));
    }
}
