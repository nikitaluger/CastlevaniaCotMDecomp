extern u8 gMainWorkspace[];
extern u8 gGameStatus[];
extern u8 gCameraState[];
extern u8 D_084E57C8[];
extern u8 gRoomCounterAdjustTable[];
extern u8 D_080E4FD4[];
static inline u8 *e388_plus4(u8 *p) { return p + 4; }
s32 applyAreaEffectBehavior(void *, void *, void *);
void turnHeadingToward(void *, s32, s32, void *);
void startEffectTimer(void *, u32, void *);
void *spawnEntity(u32, u32, u32, u32);
void setDirectionVector(void *, u32);
s32 stepDelayTimer(void *, void *);
void setSpriteScreenPosition(void *);
void spawnVariant2Effect(s32, s32, u32);
extern void *gScriptCmdCallbackTable;
extern void startScriptStep(u32, u32, s32);
extern s32 checkGlobalStateChange(void *, void *, void *);
extern void updateDisplayAndPalette(s32, s32, s32);

void sub_0807D278(void *arg0)
{
    u8 *__base_D_080E4FD4;
    u8 *__base_gMainWorkspace;
unsigned char * __repair_loop_constant;

    u8 *__base_gCameraState;
    u8 *s;
    u8 *p4;
    u8 *p8;
    u8 *p5;
    u8 *v38;
    u8 *g;
    u8 *tbl;
    s32 timer;
    s32 x;
    s32 y;
    s32 d;
    s32 diff;
    s32 diff_1;
    s32 diff_2;
    s32 accel;
    s32 speed;
    
s32 __repair_phase_v;
    s32 decel;
    u32 off1728;
    u32 off1738;
    u32 off172C;
    u32 off18C2;
    u32 off14ED;
    u32 *score;
    void *other;
    void *other_w1;
    void *other_w2;

    s = (u8 *)arg0;
    __base_gMainWorkspace = (void *) *(u8 **)(s + 0x6C); p5 = (u32) __base_gMainWorkspace + 4;
    do { v38 = *(u8 **)(s + 0x38); } while (0);
    g = gGameStatus;
    if (applyAreaEffectBehavior(s, v38, p5) != 0) return;

    timer = ++*(s32 *)(p5 + 0x10);
    off1728 = 0x1728;
    if (off1728 == 0) off1728 = 0;
    __base_gMainWorkspace = gMainWorkspace;
    __base_D_080E4FD4 = D_080E4FD4;
    x = *(s32 *)(__base_gMainWorkspace + off1728);
    tbl = (u8 *)__base_D_080E4FD4 + ((timer >> 7) & 0xf) * 8;
    __base_gCameraState = (void *) *(s32 *)tbl; __repair_loop_constant = __base_gMainWorkspace;
    off1738 = 0x1738;
    if (off1738 == 0) off1738 = 0;
do { if (*(u16 *)(__repair_loop_constant + off1738) & 0x10)
        x -= (u32) __base_gCameraState;
    else
        x += *(s32 *)tbl;
    y = *(s32 *)(tbl + 4) + *(s32 *)(__repair_loop_constant + 0x172C);
    do { turnHeadingToward(p5, x, y, p5 + 0x40); } while (0);

    diff_1 = *(s32 *)p5; d = diff_1 - x;
    if (d < 0) d = x - *(s32 *)p5;
    accel = *(s32 *)(p5 + 0x40);
    speed = accel << 5; } while (0);
    __base_D_080E4FD4 = (void *) *(s32 *)(p5 + 4); diff_2 = (u32) __base_D_080E4FD4 - y;
    decel = 0;
    if (diff_2 >= 0) {
        if (speed >= d + diff_2) decel = 1;
    } else {
        if (speed >= d - diff_2) decel = 1;
    }
    if (!(decel)) {
        accel += 0x1000;
        if (accel > 0x80000) accel = 0x80000;
    } else {
        accel -= 0x4000;
        if (accel > 0x3FFF) accel = 0x4000;
    }
    *(s32 *)(p5 + 0x40) = accel;
    setDirectionVector(p5, *(u8 *)(p5 + 0x44));

    diff = (accel >> 8) * *(s32 *)(p5 + 8);
    if (diff < 0) diff += 0xff;
    *(s32 *)p5 += diff >> 8;
    { do { __repair_phase_v = (accel >> 8) * *(s32 *)(p5 + 0xc); __repair_phase_v /= 0x100; } while (0);
    *(s32 *)(p5 + 4) += __repair_phase_v; }

    *(u16 *)v38 = *(u16 *)(__base_gMainWorkspace + 0x18C2);
    if (*(s32 *)p5 > *(s32 *)(__base_gMainWorkspace + off1728)) {
        *(u16 *)(v38 + 2) |= 0x10;
    } else {
        *(u16 *)(v38 + 2) &= 0xFFEF;
    }

    if (1) {
        if (1) {
            tbl = p5 + 0x1C;
        } else {
            tbl = p5 + 0x1C;
            if (*(u32 *)(p5 + 0x54) != 0) { timer = *(u32 *)(p5 + 0x54) - 1; *(u32 *)(p5 + 0x54) = timer;
            if (timer == 0x18) {
                other = spawnEntity(*(u32 *)(s + 0x28), 0x5D, 0x0A, 0x12);
                if (other != 0) {
                    u32 __rise;
                    u8 *o = (u8 *)other;
                    s32 a1;
                    __rise = *(u32 *)p5;
                    *(u32 *)(o + 0x7C) = __rise;
                    *(u32 *)(o + 0x8C) = *(u32 *)(p5 + 4);
                    a1 = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
                    score = (u32 *)(g + 0x2CC);
                    *score -= *(u32 *)(gRoomCounterAdjustTable + 4 + a1);
                }
            }
            goto skip; }
            startEffectTimer(tbl, 0, D_084E57C8);
            *(u32 *)(p5 + 0x54) = 0x20;
        }
    } else {
        u8 *__base_gCameraState_a1;
        __base_gCameraState_a1 = gCameraState;
        if (!(*(u16 *)(__base_gCameraState_a1 + 0x146E) & *(u16 *)(g + 0x3BC))) {
            tbl = p5 + 0x1C;
        } else {
            tbl = p5 + 0x1C;
            if (*(u32 *)(p5 + 0x54) != 0) { timer = *(u32 *)(p5 + 0x54) - 1; *(u32 *)(p5 + 0x54) = timer;
            if (timer == 0x18) {
                other_w1 = spawnEntity(*(u32 *)(s + 0x28), 0x5D, 0x0A, 0x12);
                if (other_w1 != 0) {
                    u32 __rise;
                    u8 *o = (u8 *)other_w1;
                    s32 a1;
                    __rise = *(u32 *)p5;
                    *(u32 *)(o + 0x7C) = __rise;
                    *(u32 *)(o + 0x8C) = *(u32 *)(p5 + 4);
                    a1 = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
                    score = (u32 *)(g + 0x2CC);
                    *score -= *(u32 *)(gRoomCounterAdjustTable + 4 + a1);
                }
            }
            goto skip; }
            startEffectTimer(tbl, 0, D_084E57C8);
            *(u32 *)(p5 + 0x54) = 0x20;
        }
    }
    if (*(u32 *)(p5 + 0x54) == 0) goto skip;
    timer = *(u32 *)(p5 + 0x54) - 1;
    *(u32 *)(p5 + 0x54) = timer;
    if (timer == 0x18) {
        other_w2 = spawnEntity(*(u32 *)(s + 0x28), 0x5D, 0x0A, 0x12);
        if (other_w2 != 0) {
            u32 __rise;
            u8 *o = (u8 *)other_w2;
            s32 a1;
            __rise = *(u32 *)p5;
            *(u32 *)(o + 0x7C) = __rise;
            *(u32 *)(o + 0x8C) = *(u32 *)(p5 + 4);
            score = (u32 *)(g + 0x2CC);
            a1 = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
            __rise = *(u32 *)(gRoomCounterAdjustTable + 4 + a1); *score -= __rise;
        }
    }
skip:
    if (stepDelayTimer(tbl, v38) != 0) startEffectTimer(tbl, 0, D_084E57C8);
    setSpriteScreenPosition(v38);
    if (*(u8 *)(__base_gMainWorkspace + 0x14ED) == 0x84) return;
    spawnVariant2Effect(*(s32 *)p5, *(s32 *)(p5 + 4), 0);
    startScriptStep((u32)(s + 0x18), (u32)(s + 0x22), (s32)gScriptCmdCallbackTable);
}

