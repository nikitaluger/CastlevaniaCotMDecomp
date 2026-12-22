extern s32 spawnProjectileByType(s32 a, u8 b, s32 c, s32 d, s32 e);
extern void invokeScriptStep(void *a, void *b, s32 c);

/* Script-step callback: on every fourth step past 0x10, spawns a projectile
 * ahead of the companion (offset by its facing direction) with an incrementing
 * counter; at step 0x90 it resets the step and redirects the script. */
/**
 * Script-step callback: on every fourth step past 0x10 it spawns a projectile ahead of the companion,
 * offset by the companion's facing direction, with an incrementing counter; at step 0x90 it resets the
 * step and redirects the script.
 */
void tickProjectileSpawner(u8 *self)
{
    u8 *companion = *(u8 **)(self + 0x38);
    u8 *scriptState = *(u8 **)(self + 0x3C);
    u8 *spawnControl = scriptState + 0x48;
    s32 spawnX;
    s32 spawnY;

    u8 step = *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19);
    if ((step & 3) == 0 && step > 0x10) {
        u16 facingFlag = *(u16 *)(companion + 2) & 0x10;
        s32 direction = -1;
        if (facingFlag) {
            direction = 1;
        }
        spawnX = *(s32 *)(scriptState + 8) - (direction << 20);
        spawnY = *(s32 *)(scriptState + 0xC) + 0xFFE80000;
        spawnProjectileByType(1, *(u8 *)(spawnControl + 9), spawnX, spawnY, direction);
        *(u8 *)(spawnControl + 9) = *(u8 *)(spawnControl + 9) + 1;
    }

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x90) {
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *callbackTable = (s32 *)0x08671BB0;
            invokeScriptStep(self + 0x18, self + 0x22, *callbackTable);
        }
    }
}
