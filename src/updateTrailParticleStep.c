s32 randomSignedOffset(s32);
s32 getSpriteFacingSign(s32);
s32 isOutsideCameraBounds(s32, s32);
void spawnEffectAt(s32, s32, s32);
void sub_080C31E0(void *, s32);

/**
 * Spawns a trail particle with random offset in front of the actor when the
 * current script step flag is 1, then switches to the actor's off-screen state
 * when it leaves the camera bounds.
 */
void updateTrailParticleStep(void *actor)
{
    s32 sprite = *(s32 *)((u8 *)actor + 0x38);
    void *body = *(void **)((u8 *)actor + 0x3C);
    s32 randX, randY;
    u8 stepFlag;

    stepFlag = *(u8 *)((u8 *)actor + (*(s16 *)((u8 *)actor + 0x22)) * 2 + 0x19);
    if ((stepFlag & 7) == 1) {
        randX = randomSignedOffset(0x10000) << 3;
        randY = randomSignedOffset(0x10000) << 3;
        if (getSpriteFacingSign(sprite) < 0) {
            s32 xOff = randX + 0x180000;
            s32 spawnX = *(s32 *)((u8 *)body + 8) + xOff;
            s32 yOff = randY + 0x10000;
            s32 spawnY = *(s32 *)((u8 *)body + 0xC) + yOff;
            spawnEffectAt(spawnX, spawnY, 8);
        } else {
            s32 xOff = randX + 0xFFE80000;
            s32 spawnX = *(s32 *)((u8 *)body + 8) + xOff;
            s32 yOff = randY + 0x10000;
            s32 spawnY = *(s32 *)((u8 *)body + 0xC) + yOff;
            spawnEffectAt(spawnX, spawnY, 8);
        }
    }
    if (isOutsideCameraBounds(*(s32 *)((u8 *)body + 8), *(s32 *)((u8 *)body + 0xC)) == 1) {
        sub_080C31E0(actor, *(s32 *)((u8 *)actor + 0x24));
    }
}
