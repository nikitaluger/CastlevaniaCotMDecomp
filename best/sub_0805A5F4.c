extern void setAnimationFrame(void *, void *, u16, u8);
extern void startScriptStep(void *, void *, void *);
extern s32 fixedPointDistance(s32, s32);
extern void *gScriptCmdCallbackTable;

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

typedef struct { s32 f_0; s32 f_4; u16 f_8; s16 f_A; char pad_C[0x3C]; } __repair_stride_chase;
void sub_0805A5F4(u8 *arg0) {
    __repair_stride_chase *chase;
    u8 *work;
    void *sprite;
    u8 *anim;
    WS_0805A5F4 *world;
    void **handlers;
    u32 timer;

    sprite = *(void **)(arg0 + 0x38);
    chase = (__repair_stride_chase *) (*(u8 **)(arg0 + 0x3C));
    work = *(u8 **)(arg0 + 0x3C);
    anim = work + 0x34;
    chase += 1;

    setAnimationFrame(sprite, anim, 9, 0);
    if (chase->f_A == 0) {
        s32 zero = 0;
        chase->f_8 = 10;
        *(u8 *)(arg0 + *(s16 *)(arg0 + 0x22) * 2 + 0x19) = zero;
        handlers = &gScriptCmdCallbackTable;
        startScriptStep(arg0 + 0x18, arg0 + 0x22, *handlers);
        return;
    } else {
        s32 zero;
        if (gCameraState.keyInput & 0xF0)
            chase->f_8 -= 0x0A;
        world = &gMainWorkspace;
        if (world->chaseMode == 0xA9)
            chase->f_8 = 0;
        timer = chase->f_8;
        timer--;
        zero = 0;
        chase->f_8 = timer;
        if ((s32)(timer << 16) < 0) {
            chase->f_A = zero;
            world->chaserCount--;
        } else {
            s32 tx = world->targetX + chase->f_0;
            s32 ty = (chase->f_4 + 0xFFF80000) + world->targetY;
            if (fixedPointDistance(tx - *(s32 *)(work + 8), ty - *(s32 *)(work + 0xC)) > 0x80000) {
                chase->f_A = zero;
                world->chaserCount--;
            } else {
                *(s32 *)(work + 0x10) = tx - *(s32 *)(work + 8);
                *(s32 *)(work + 0x14) = ty - *(s32 *)(work + 0xC);
            }
        }
    }
}
