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

/* Spawn-time setup for an entity: allocate its motion object and sprite view,
 * seed the sprite index and clear the animation-frame slot, run the first
 * animation command, then dispatch the callback chosen by the animation state. */
/**
 * Spawns an entity: allocates its 0x68-byte work slot (slot 3), then allocates and links a sprite
 * object; seeds the sprite index from gMainWorkspace.spriteIndex, clears the current animation-frame
 * slot, launches the first animation script command, advances the frame, and dispatches the
 * animation-state callback from the entity's callback table for the new frame. On allocation failure
 * it runs the entity's callback at +0x24 instead.
 */
void spawnEffect(void *entity)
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
            s32 animIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + animIndex * 2 + 0x19) = zero;
        }
    }

    {
        const u32 *animCmds = (const u32 *)0x08671BB0;
        void *scriptState = self + 0x18;
        invokeScriptStep(scriptState, self + 0x22, *animCmds);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        scriptState = (u8 *)scriptState + *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)scriptState * 4));
    }
}
