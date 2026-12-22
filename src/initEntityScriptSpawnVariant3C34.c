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
 * Spawn-time setup for a scripted entity: reserves a 0x68-byte work slot and a
 * sprite object, seeds the sprite index from the main workspace and clears the
 * animation-frame counter, starts the first script command, then dispatches the
 * handler selected by the animation state.
 */
void initEntityScriptSpawnVariant3C34(void *entity)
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
    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000006;
    {
        u16 spriteIndex = gMainWorkspace.spriteIndex;
        u32 zeroValue = 0;
        *(u16 *)sprite = spriteIndex;

        {
            s32 scriptIndex = *(s16 *)(self + 0x22);
            *(u8 *)(self + scriptIndex * 2 + 0x19) = zeroValue;
        }
    }

    {
        const u32 *cmdTable = gScriptCallbackTable;
        void *scriptCursor = self + 0x18;
        invokeScriptStep(scriptCursor, self + 0x22, *cmdTable);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        scriptCursor = (u8 *)scriptCursor + *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)scriptCursor * 4));
    }
}
