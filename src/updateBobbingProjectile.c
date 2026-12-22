extern s32 setAnimationFrame(void *, void *, s32, s32);
extern s32 isObjectInView(void *, s32, s32, s32, s32, s32);
extern s32 setPolarOffset(void *, s32, s32);
extern s32 absXFromFocus(s32);
extern s32 sub_080C31E0(u16, s32);
extern s32 invokeScriptStep(void *, void *, s32);

/* Steering block for bobbing projectile motion. */
struct BobbingSteer {
    s32 base;
    u32 phase;
    s32 angle;
};

/**
 * Updates a bobbing projectile: advances a phase-driven vertical sine bob, and
 * when the projectile is on-screen near the target locks its heading and starts
 * the end script callback.
 */
void updateBobbingProjectile(void *entity)
{
    void *spriteObj;
    void *motion;
    void *animState;
    struct BobbingSteer *steer;
    u32 phase;
    s32 yVel;
    int callback;

    spriteObj = *(void **)((u8 *)entity + 0x38);
    motion = *(void **)((u8 *)entity + 0x3C);
    animState = (u8 *)motion + 0x34;
    steer = (struct BobbingSteer *)((u8 *)motion + 0x48);

    setAnimationFrame(spriteObj, animState, 0, 1);
    phase = steer->phase + 0x800;
    phase &= 0xFFFF;
    steer->phase = phase;
    yVel = ((sub_080C31E0((u16)phase, *(s32 *)0x08671BFC) << 1) + steer->base) - (*(s32 *)((u8 *)motion + 0x0C));
    *(s32 *)((u8 *)motion + 0x14) = yVel;

    if (isObjectInView(*(void **)((u8 *)motion + 8), *(s32 *)((u8 *)motion + 0x0C), 0, 0, 0, 0) != 0) {
        if (absXFromFocus(*(s32 *)((u8 *)motion + 8)) <= 0x680000) {
            setPolarOffset(motion, steer->angle, 0x28000);
            *(u8 *)((u8 *)entity + (*(s16 *)((u8 *)entity + 0x22) * 2) + 0x19) = 0;
            callback = 0x08671BB0;
            invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *(s32 *)callback);
        }
    }
}
