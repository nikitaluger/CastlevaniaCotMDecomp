extern void setAnimationFrame(void *sprite, void *animState, s32 frame, s32 mode);
extern void advanceMotion(void *motion, s32 gravity);
extern void setPolarOffset(void *motion, s32 angle, s32 speed);
extern void applyHomingContactRecoil(void *sprite, void *animState, void *motion, void *steer);
extern void invokeScriptStep(void *scriptCtx, void *scriptIndexPtr, u32 callback);

/* Steering block at motion+0x48: +4 is speed (s32), +8 is angle (u32). */
struct HomingSteer {
    u8 _pad0[4];
    s32 speed;
    u32 angle;
};

/**
 * Updates a returning homing projectile: each frame decreases speed, updates polar
 * motion and applies recoil. When speed reaches zero, reverses direction, resets
 * speed, sets animation frame 0xA, clears a per-projectile flag, and runs the end
 * script callback from the global table.
 */
void updateReturningProjectile(void *projectile)
{
    void *spriteObj;
    void *motion;
    void *animState;
    struct HomingSteer *steer;
    u32 *endScriptCallbackTable;

    spriteObj = *(void **)((u8 *)projectile + 0x38);
    motion = *(void **)((u8 *)projectile + 0x3C);
    animState = (u8 *)motion + 0x34;
    steer = (struct HomingSteer *)((u8 *)motion + 0x48);

    steer->speed = steer->speed + 0xFFFFE000;
    setPolarOffset(motion, steer->angle, steer->speed);
    applyHomingContactRecoil(spriteObj, animState, motion, steer);
    advanceMotion(motion, 0);

    if (steer->speed <= 0) {
        steer->angle = (steer->angle + 0x8000) & 0xFFFF;
        steer->speed = 0x20000;
        setPolarOffset(motion, steer->angle, steer->speed);
        setAnimationFrame(spriteObj, animState, 0xA, 0);
        *(u8 *)((u8 *)projectile + ((s32)*(s16 *)((u8 *)projectile + 0x22) * 2) + 0x19) = 0;
        endScriptCallbackTable = (u32 *)0x08671BB0;
        invokeScriptStep((u8 *)projectile + 0x18, (u8 *)projectile + 0x22, *endScriptCallbackTable);
    }
}
