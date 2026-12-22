/* Spawn-time setup for an animated sprite entity: allocate its work slot and
 * sprite view, seed the sprite index from the global counter and clear the
 * first animation frame slot, run the first animation command, then dispatch
 * the animation-state callback chosen from the entity's command table. */
s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void invokeScriptStep(void *, void *, s32);
void _call_via_r1(void *entity, void *callback);

struct S_02025FF0 {
    u8 _0x000[0x18C2];
    u16 spriteIndex;
};
extern struct S_02025FF0 gMainWorkspace;

extern u32 gScriptCallbackTable[];

void spawnEffectInit(void *entity)
{
    u8 *self = (u8 *)entity;
    void *sprite;

    if (allocWorkSlot(entity, 0, 0x68, 3) == 0)
    {
        /* Spawn failed: run the entity's failure callback. */
        _call_via_r1(entity, *(s32 *)(self + 0x24));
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
        const u32 *animScript = gScriptCallbackTable;
        void *animState = self + 0x18;
        invokeScriptStep(animState, self + 0x22, *animScript);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        animState = (u8 *)animState + *(s16 *)(self + 0x22) * 2;
        /* Run the animation command callback for the current command byte. */
        _call_via_r1(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)animState * 4));
    }
}
