s32 allocWorkSlot(void *, s32, s32, s32);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *);
void invokeScriptStep(void *, void *, s32);
void _call_via_r1(void *, s32);

struct S_02025FF0 {
    u8 _0x000[0x18C2];
    u16 spriteIndex;
};
extern struct S_02025FF0 gMainWorkspace;

extern u32 gScriptCallbackTable[];

/**
 * Spawn-time setup for a scripted entity: allocates its work slot and sprite object, seeds the sprite
 * index and clears its animation-frame slot, runs the first script command, then dispatches to the
 * handler chosen by the animation state.
 */
void initEntityScriptSpawn04VariantBFB4(void *entity)
{
    u8 *self = (u8 *)entity;
    void *sprite;

    if (allocWorkSlot(entity, 0, 0x68, 3) == 0)
    {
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
        u32 zeroValue = 0;
        *(u16 *)sprite = spriteIndex;

        {
            s32 animIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + animIndex * 2 + 0x19) = zeroValue;
        }
    }

    {
        const u32 *scriptCmds = gScriptCallbackTable;
        void *scriptCursor = self + 0x18;
        invokeScriptStep(scriptCursor, self + 0x22, *scriptCmds);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        scriptCursor = (u8 *)scriptCursor + *(s16 *)(self + 0x22) * 2;
        _call_via_r1(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)scriptCursor * 4));
    }
}
