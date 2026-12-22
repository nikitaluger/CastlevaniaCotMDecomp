s32 allocWorkSlot(void *entity, s32 a, s32 b, s32 c);
void *allocSpriteObject(void);
void cleanupFailedEffectSpawn(void *entity);
void invokeScriptStep(void *ctx, void *indexPtr, s32 callback);
void sub_080C31E0(void *entity, s32 value);

struct GameState {
    u8 _0x000[0x18C2];
    u16 w;
};
extern struct GameState gMainWorkspace;

extern u32 gScriptCallbackTable[];

/**
 * Spawns a projectile effect: reserves a work slot, allocates and initializes an
 * effect sprite object, then runs the end script callback and advances script state.
 */
void createProjectileEffect(void *entity)
{
    u8 *self = (u8 *)entity;
    void *effect;

    if (allocWorkSlot(entity, 0, 0x68, 3) == 0) {
        sub_080C31E0(entity, *(s32 *)(self + 0x24));
        return;
    }

    effect = allocSpriteObject();
    if (effect == 0) {
        cleanupFailedEffectSpawn(entity);
        return;
    }

    *(void **)(self + 0x38) = effect;
    *(u32 *)((u8 *)effect + 0x1C) = 0x80000005;
    {
        u16 w = gMainWorkspace.w;
        u32 z = 0;
        *(u16 *)effect = w;

        {
            s32 idx = *(s16 *)(self + 0x22);
            *(u8 *)(self + idx * 2 + 0x19) = (u8)z;
        }
    }

    {
        const u32 *callback = (const u32 *)0x08671BB0;
        void *frameByte = self + 0x18;
        invokeScriptStep(frameByte, self + 0x22, *callback);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) += 1;
        frameByte = (u8 *)frameByte + *(s16 *)(self + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)(*(u32 *)(self + 0x14) + *(u8 *)frameByte * 4));
    }
}
