extern void setAnimationFrame(void *, void *, u16, u8);
extern void _call_via_r2(void *, void *, void *);
extern s32 fixedPointDistance(s32, s32);
extern void *gMainObjTimerCallbacks;

extern struct { u8 _0[0x146C]; u16 keyInput; } gCameraState;
typedef struct {
    u8 _0[0x14ED];
    u8 chaseMode;
    u8 _1[0x1728 - 0x14EE];
    s32 targetX;
    s32 targetY;
    u8 _2[0x18BC - 0x1730];
    u16 chaserCount;
} WS_0805A5F4;
extern WS_0805A5F4 gMainWorkspace;

void sub_0805A5F4(u8 *arg0) {
    u8 *chase;
    u8 *work;
    void *sprite;
    u8 *anim;
    WS_0805A5F4 *world;
    void **handlers;
    u32 timer;

    sprite = *(void **)(arg0 + 0x38);
    chase = *(u8 **)(arg0 + 0x3C);
    work = *(u8 **)(arg0 + 0x3C);
    anim = work + 0x34;
    chase = chase + 0x48;

    setAnimationFrame(sprite, anim, 9, 0);
    if (*(s16 *)(chase + 0x0A) == 0) {
        s32 zero = 0;
        *(u16 *)(chase + 8) = 10;
        *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = zero;
        handlers = &gMainObjTimerCallbacks;
        _call_via_r2(arg0 + 0x18, arg0 + 0x22, *handlers);
        return;
    } else {
        s32 zero;
        if (gCameraState.keyInput & 0xF0)
            *(u16 *)(chase + 8) -= 0x0A;
        world = &gMainWorkspace;
        if (world->chaseMode == 0xA9)
            *(u16 *)(chase + 8) = 0;
        timer = *(u16 *)(chase + 8);
        timer--;
        zero = 0;
        *(u16 *)(chase + 8) = timer;
        if ((s32)(timer << 16) < 0) {
            *(s16 *)(chase + 0x0A) = zero;
            world->chaserCount--;
        } else {
            s32 tx = world->targetX + *(s32 *)chase;
            s32 ty = (*(s32 *)(chase + 4) + 0xFFF80000) + world->targetY;
            if (fixedPointDistance(tx - *(s32 *)(work + 8), ty - *(s32 *)(work + 0xC)) > 0x80000) {
                *(s16 *)(chase + 0x0A) = zero;
                world->chaserCount--;
            } else {
                *(s32 *)(work + 0x10) = tx - *(s32 *)(work + 8);
                *(s32 *)(work + 0x14) = ty - *(s32 *)(work + 0xC);
            }
        }
    }
}
