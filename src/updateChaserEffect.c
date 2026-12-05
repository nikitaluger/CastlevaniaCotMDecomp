extern s32 fixedPointDistance(s32, s32);
extern void setAnimationFrame(void *, void *, u16, u8);
extern void _call_via_r3(void *, void *, s32, s32);

extern struct { u8 _0[0x146C]; u16 keyInput; } gCameraState;
typedef struct {
    u8 _0[0x14ED];
    u8 chaseMode;                   /* 0xA9 cancels the chase */
    u8 _1[0x174C - 0x14EE];
    s32 followX;                    /* point the effect homes in on */
    s32 followY;
    u8 _2[0x18BC - 0x1754];
    u16 chaserCount;                /* effects currently chasing */
} S_25FF0;
extern S_25FF0 gMainWorkspace;
extern s32 gScriptStepCallbacks;

/* Homing-effect state: play pose 0x10, then run the chase countdown (drains
 * 10 extra frames while a direction key is held, canceled immediately by
 * chaseMode 0xA9). On expiry or when the follow point is beyond 128 pixels,
 * clear velocity, drop the chaser count, mark finished and dispatch the next
 * state; otherwise steer velocity toward the follow point. */
void updateChaserEffect(u8 *actor)
{
    u8 *control;
    u8 *work;
    void *sprite;
    u8 *animArg;
    S_25FF0 *world;
    s32 *handlerPtr;
    u32 timer;

    sprite = *(void **)(actor + 0x38);
    control = *(u8 **)(actor + 0x3C);
    work = *(u8 **)(actor + 0x3C);
    animArg = work + 0x34;
    control = control + 0x48;

    setAnimationFrame(sprite, animArg, 0x10, 0);
    if (*(s16 *)(control + 0x0A) == 0) {
        *(s32 *)(work + 0x14) = 0;
        *(s32 *)(work + 0x10) = 0;
        actor[*(s16 *)(actor + 0x22) * 2 + 0x19] = 0;
        handlerPtr = &gScriptStepCallbacks;
        _call_via_r3(actor + 0x18, actor + 0x22, 2, *handlerPtr);
    } else {
        s32 zero;
        if (gCameraState.keyInput & 0xF0)
            *(u16 *)(control + 8) -= 0x0A;
        world = &gMainWorkspace;
        if (world->chaseMode == 0xA9)
            *(u16 *)(control + 8) = 0;
        timer = *(u16 *)(control + 8);
        timer--;
        zero = 0;
        *(u16 *)(control + 8) = timer;
        if ((s32)(timer << 16) < 0) {
            *(s16 *)(control + 0x0A) = zero;
            world->chaserCount--;
        } else {
            s32 followX = *(s32 *)((u8 *)world + 0x174C);
            s32 followY = *(s32 *)((u8 *)world + 0x1750);
            if (fixedPointDistance(followX - *(s32 *)(work + 8), followY - *(s32 *)(work + 0xC)) > 0x200000) {
                *(s16 *)(control + 0x0A) = zero;
                world->chaserCount--;
            } else {
                *(s32 *)(work + 0x10) = followX - *(s32 *)(work + 8);
                *(s32 *)(work + 0x14) = followY - *(s32 *)(work + 0xC);
            }
        }
    }
}
