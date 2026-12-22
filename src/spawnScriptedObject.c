#ifndef M2C_DEFINES
#define M2C_DEFINES
#endif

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

/* Spawns a scripted object: allocates its work slot and sprite object,
 * wires up the sprite (graphics id 0x80000004, sprite index taken from the
 * workspace counter), clears the current step's timer byte, starts the first
 * script step with the main-object timer callback, bumps that timer and
 * dispatches the step's handler through the entity's script-command table.
 * If either allocation fails, the entity's cleanup callback is run instead. */
void spawnScriptedObject(void *entity)
{
    u8 *ent = (u8 *)entity;
    void *sprite;

    if (allocWorkSlot(entity, 0, 0x68, 3) == 0)
    {
        _call_via_r1(entity, *(s32 *)(ent + 0x24));
        return;
    }

    sprite = allocSpriteObject();
    if (sprite == 0)
    {
        cleanupFailedEffectSpawn(entity);
        return;
    }

    *(void **)(ent + 0x38) = sprite;
    *(u32 *)((u8 *)sprite + 0x1C) = 0x80000004;
    {
        u16 spriteIdx = gMainWorkspace.spriteIndex;
        u32 zero = 0;
        *(u16 *)sprite = spriteIdx;

        {
            s32 stepIdx = *(s16 *)(ent + 0x22);
            *(u8 *)(ent + stepIdx * 2 + 0x19) = zero;
        }
    }

    {
        const u32 *timerCbTable = gScriptCallbackTable;
        void *stepPtr = ent + 0x18;
        invokeScriptStep(stepPtr, ent + 0x22, *timerCbTable);
        *(u8 *)(ent + *(s16 *)(ent + 0x22) * 2 + 0x19) += 1;
        stepPtr = (u8 *)stepPtr + *(s16 *)(ent + 0x22) * 2;
        _call_via_r1(entity, *(u32 *)(*(u32 *)(ent + 0x14) + *(u8 *)stepPtr * 4));
    }
}
