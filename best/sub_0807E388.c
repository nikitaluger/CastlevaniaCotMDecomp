struct E388Workspace {
    u8 pad0[0x24];
    u32 f24;
    u8 pad28[2];
    u16 f2A;
    u8 pad2C[0x14C1];
    u8 f14ED;
    u8 pad14EE[0x23A];
    u32 f1728;
    u32 f172C;
    u8 pad1730[8];
    u16 f1738;
    u8 pad173A[0x188];
    u16 f18C2;
};
extern struct E388Workspace gMainWorkspace;
extern u8 gGameStatus[];
extern u8 gCameraState[];
extern u8 D_084E80D8[];
extern u8 gRoomCounterAdjustTable[];
extern u8 D_080E50D4[];
static inline u8 *e388_plus4(u8 *p) { return p + 4; }
s32 applyAreaEffectBehavior(void *);
void turnHeadingToward(void *, s32, s32, void *);
void startEffectTimer(void *, u32, void *);
void *spawnEntity(u32, u32, u32, u32);
void setDirectionVector(void *, u32);
s32 stepDelayTimer(void *, void *);
void setSpriteScreenPosition(void *, void *);
void spawnVariant2Effect(s32, s32, u32);
void sub_080C31E0(u32, u32);

void sub_0807E388(void *arg0)
{
    u8 *__base_gCameraState;
    u8 *s, *p4, *p8, *p5, *v38, *g, *tbl, *r6;
    s32 timer, x, y, d, diff, accel, speed, v, decel;
    u32 *score;
    void *other;
    void *other_w1;
    void *other_w2;

    s = (u8 *)arg0;
    p4 = *(u8 **)(s + 0x6C);
    p8 = e388_plus4(p4);
    do { v38 = *(u8 **)(s + 0x38); } while (0);
    p5 = p8;
    g = gGameStatus;
    if (applyAreaEffectBehavior(s) != 0) return;

    timer = ++*(s32 *)(p5 + 0x10);
    x = *(s32 *)((u8 *)&gMainWorkspace + 0x1728);
    tbl = (u8 *)D_080E50D4 + ((timer >> 7) & 0xf) * 8;
    __base_gCameraState = (void *) *(s32 *)tbl; do {
  u8 *temp; if (gMainWorkspace.f1738 & 0x10)
        x -= (u32) __base_gCameraState;
    else
        x += *(s32 *)tbl;
    temp = (u8 *)&gMainWorkspace;
    y = *(s32 *)(tbl + 4) + *(s32 *)(temp + 0x172C);
    turnHeadingToward(p5, x, y, p5 + 0x40);

    d = *(s32 *)p5 - x;
    other_w1 = (void *) *(s32 *)p5; if (d < 0) d = x - (u32) other_w1;
    accel = *(s32 *)(p5 + 0x40);
    speed = accel << 5; } while (0);
    other_w2 = (void *) *(s32 *)(p5 + 4); diff = (u32) other_w2 - y;
    decel = 0;
    if (diff >= 0) {
        if (speed >= d + diff) decel = 1;
    } else {
        if (speed >= d - diff) decel = 1;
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

    v = (accel >> 8) * *(s32 *)(p5 + 8);
    if (v >= 0) v += 0xff;
    *(s32 *)p5 += v >> 8;
    do { v = (accel >> 8) * *(s32 *)(p5 + 0xc);
    if (v >= 0) v += 0xff;
    *(s32 *)(p5 + 4) += v >> 8; } while (0);

    if (gMainWorkspace.f24 != 0) {
        if (!(gMainWorkspace.f2A & *(u16 *)(g + 0x3BC))) {
            r6 = p5 + 0x1C;
        } else {
            r6 = p5 + 0x1C;
            if (*(u32 *)(p5 + 0x54) != 0) { timer = *(u32 *)(p5 + 0x54) - 1; *(u32 *)(p5 + 0x54) = timer;
            if (timer == 0x18) {
                other = spawnEntity(*(u32 *)(s + 0x28), 0x5D, 0x0A, 0x12);
                if (other != 0) {
                    u8 *o = (u8 *)other;
                    s32 a1;
                    *(u32 *)(o + 0x7C) = *(u32 *)p5;
                    *(u32 *)(o + 0x8C) = *(u32 *)(p5 + 4);
                    a1 = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
                    score = (u32 *)(g + 0x2CC);
                    *score -= *(u32 *)(gRoomCounterAdjustTable + 4 + a1);
                }
            }
            goto skip; }
            startEffectTimer(r6, 0, D_084E80D8);
            *(u32 *)(p5 + 0x54) = 0x20;
        }
    } else {
        u8 *__base_gCameraState_a1;
        __base_gCameraState_a1 = gCameraState;
        if (!(*(u16 *)(__base_gCameraState_a1 + 0x146E) & *(u16 *)(g + 0x3BC))) {
            r6 = p5 + 0x1C;
        } else {
            r6 = p5 + 0x1C;
            if (*(u32 *)(p5 + 0x54) != 0) { timer = *(u32 *)(p5 + 0x54) - 1; *(u32 *)(p5 + 0x54) = timer;
            if (timer == 0x18) {
                other_w1 = spawnEntity(*(u32 *)(s + 0x28), 0x5D, 0x0A, 0x12);
                if (other_w1 != 0) {
                    u8 *o = (u8 *)other_w1;
                    s32 a1;
                    *(u32 *)(o + 0x7C) = *(u32 *)p5;
                    *(u32 *)(o + 0x8C) = *(u32 *)(p5 + 4);
                    a1 = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
                    score = (u32 *)(g + 0x2CC);
                    *score -= *(u32 *)(gRoomCounterAdjustTable + 4 + a1);
                }
            }
            goto skip; }
            startEffectTimer(r6, 0, D_084E80D8);
            *(u32 *)(p5 + 0x54) = 0x20;
        }
    }
    if (*(u32 *)(p5 + 0x54) == 0) goto skip;
    timer = *(u32 *)(p5 + 0x54) - 1;
    *(u32 *)(p5 + 0x54) = timer;
    if (timer == 0x18) {
        other_w2 = spawnEntity(*(u32 *)(s + 0x28), 0x5D, 0x0A, 0x12);
        if (other_w2 != 0) {
            u8 *o = (u8 *)other_w2;
            s32 a1;
            *(u32 *)(o + 0x7C) = *(u32 *)p5;
            *(u32 *)(o + 0x8C) = *(u32 *)(p5 + 4);
            a1 = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
            score = (u32 *)(g + 0x2CC);
            *score -= *(u32 *)(gRoomCounterAdjustTable + 4 + a1);
        }
    }
skip:
    *(u16 *)v38 = gMainWorkspace.f18C2;
    if (*(s32 *)(p5 + 4) > *(s32 *)((u8 *)&gMainWorkspace + 0x1728)) {
        *(u16 *)(v38 + 2) |= 0x10;
    } else {
        *(u16 *)(v38 + 2) &= 0xFFEF;
    }
    if (stepDelayTimer(r6, v38) == 0) startEffectTimer(r6, 0, D_084E80D8);
    setSpriteScreenPosition(v38, p5);
    if (*(u8 *)((u8 *)&gMainWorkspace + 0x14ED) == 0x87) return;
    spawnVariant2Effect(*(s32 *)p5, *(s32 *)(p5 + 4), 0);
    sub_080C31E0((u32)s, score[9]);
}
