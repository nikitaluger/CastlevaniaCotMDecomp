/* Spawns a projectile at two points of a countdown, then re-dispatches the
   entity once its behavior counter reaches 0xF0. */
s32 setFacingDirection(void *, s32);
s32 updateProjectileOffset(void *, void *);
s32 spawnProjectile(s32, s32, s8);
void invokeScriptStep(void *, void *, s32);

void handleProjectileSpawn(void *entity) {
    u8 *entityPtr;
    u8 *work;
    u8 *actor;
    u32 fx;
    s32 spawnX;
    u8 *dirPtr;
    s32 *callbackPtr;
    s32 timer;
    s32 yOffset;
    s32 dir;

    entityPtr = (u8 *)entity;
    work = *(u8 **)(entityPtr + 0x3C);
    fx = (u32)(work + 0x48);
    actor = *(u8 **)(entityPtr + 0x4C);

    updateProjectileOffset(work, (void *)fx);
    setFacingDirection(actor, *(s32 *)(work + 0x08));
    *(s32 *)(fx + 0x4C) = *(s32 *)(fx + 0x4C) - 1;
    timer = *(s32 *)(fx + 0x4C);
    if (timer != 0) {
        if (timer == 0x14) {
            dirPtr = actor + 0x35;
            dir = (s8)(*(s8 *)(actor + 0x35));
            spawnX = *(s32 *)(work + 0x08) - (u32)(dir * 0x180000);
            yOffset = *(s32 *)(work + 0x0C);
            fx = 0x240000;
            goto block_4;
        }
    } else {
        *(s32 *)(fx + 0x4C) = 0x28;
        dirPtr = actor + 0x35;
        dir = (s8)(*(s8 *)(actor + 0x35));
        spawnX = *(s32 *)(work + 0x08) + (u32)(dir * 0x350000);
        yOffset = *(s32 *)(work + 0x0C);
        fx = 0x230000;
block_4:
        spawnProjectile(spawnX, yOffset + fx, *(s8 *)dirPtr);
    }
    {
        u8 *counterPtr = (u8 *)((*(s16 *)(entityPtr + 0x22)) * 2 + (u32)entityPtr);
        if (counterPtr[0x19] == 0xF0) {
            counterPtr[0x19] = 0;
            callbackPtr = (s32 *)0x08671BB0;
            invokeScriptStep(entityPtr + 0x18, entityPtr + 0x22, *callbackPtr);
        }
    }
}
