extern void stepAnimationTrack(void *sprite, void *animState);
extern void advanceMotion(void *motion, s32 gravity);
extern void setPolarOffset(void *motion, s32 angle, s32 speed);
extern void sub_08049160(void *sprite, void *animState, void *steerOrReq, s32 frame);
extern void sub_080C31E8(void *scriptCtx, void *scriptIndexPtr, s32 mode, u32 callback);

/* Steering block at motion+0x48: +4 is speed (s32), +8 is angle (u32). */
struct HomingSteer {
    u8 _pad0[4];
    s32 speed;
    u32 angle;
};

/**
 * Updates a homing projectile: adjusts speed based on a state byte, applies polar
 * motion and animation stepping, and when the state reaches 0x14 triggers a script
 * callback and resets the state byte.
 */
void updateHomingProjectileTracking(void *entity)
{
    void *spriteObj;
    void *motion;
    void *animState;
    struct HomingSteer *steer;
    u32 *scriptCallbackTable;

    spriteObj = *(void **)((u8 *)entity + 0x38);
    motion = *(void **)((u8 *)entity + 0x3C);
    animState = (u8 *)motion + 0x34;
    steer = (struct HomingSteer *)((u8 *)motion + 0x48);

    if (*(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) <= 0x13) {
        steer->speed = steer->speed + 0x2000;
    } else {
        steer->speed = steer->speed + 0xFFFFE000;
    }
    setPolarOffset(motion, steer->angle, steer->speed);
    stepAnimationTrack(spriteObj, animState);
    advanceMotion(motion, 0);

    if (*(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) == 0x14) {
        sub_08049160(spriteObj, animState, steer, 0);
        *(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) = 0;
        scriptCallbackTable = (u32 *)0x08671BD0;
        sub_080C31E8((u8 *)entity + 0x18, (u8 *)entity + 0x22, 0, *scriptCallbackTable);
    }
}
