struct EC4CWorkspace {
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
extern struct EC4CWorkspace gMainWorkspace;
extern u8 gGameStatus[];
extern u8 gCameraState[];
extern u8 D_084E80D8[];
extern u8 gRoomCounterAdjustTable[];
extern u8 D_080E50D4[];

s32 applyAreaEffectBehavior(void *, s32, void *);
void turnHeadingToward(void *, s32, s32, void *);
void startEffectTimer(void *, u32, void *);
void setDirectionVector(void *, u32);
s32 stepDelayTimer(void *, void *);
void setSpriteScreenPosition(void *, void *);
void spawnVariant2Effect(s32, s32, u32);
void sub_080C31E0(u32, u32);

typedef struct { unsigned char pad_0[6]; unsigned short field_6; unsigned short field_8; unsigned char pad_A[10]; unsigned short field_14; } __repair_record_obj_b1;
void sub_0807EC4C(void *arg0)
{
    u8 *__base_D_080E50D4;
    u8 *s, *p4, *p5, *v38, *g, *tbl;
    s32 timer, x, y, d, accel, speed, v;
    u32 *score;
    void *obj_1;
void *__repair_phase_obj_1;
    void *obj_2;
    void *obj_b1;
    void *obj_b1_b1;
    void *obj_b1_b2;
    void *obj_b1_c;
    void *obj_b1_d;

    do { g = gGameStatus;
    p4 = *(u8 **)(s + 0x6C);
    p5 = p4 + 4;
    v38 = *(u8 **)(s + 0x38);
    s = (u8 *)arg0;
    if (applyAreaEffectBehavior(s, (s32)v38, p5) != 0) return;

    timer = ++*(s32 *)(p5 + 0x10);
    x = *(s32 *)((u8 *)&gMainWorkspace + 0x1728); } while (0);
    do { __base_D_080E50D4 = D_080E50D4;
    tbl = (u8 *)__base_D_080E50D4 + ((timer >> 7) & 0xf) * 8;
    obj_1 = (void *) *(s32 *)tbl; if (gMainWorkspace.f1738 & 0x10)
        x -= (u32) obj_1;
    else
        x += *(s32 *)tbl;
    __repair_phase_obj_1 = (void *) *(s32 *)(tbl + 4); y = (u32) __repair_phase_obj_1 + *(s32 *)((u8 *)&gMainWorkspace + 0x172C);
    do { turnHeadingToward(p5, x, y, p5 + 0x40); } while (0);

    d = *(s32 *)p5 - x;
    obj_b1_d = (void *) *(s32 *)p5; if (d < 0) d = x - (u32) obj_b1_d; } while (0);
    accel = *(s32 *)(p5 + 0x40);
    speed = accel << 6;
    timer = *(s32 *)(p5 + 4) - y;
    if (timer >= 0) {
        if (speed >= d + timer) {
            accel += 0x1000;
            if (accel > 0x80000) accel = 0x80000;
        } else {
            accel -= 0x4000;
            if (accel < 0x4000) accel = 0x4000;
        }
    } else {
        if (speed >= d - timer) {
            accel += 0x1000;
            if (accel > 0x80000) accel = 0x80000;
        } else {
            accel -= 0x4000;
            if (accel < 0x4000) accel = 0x4000;
        }
    }
    *(s32 *)(p5 + 0x40) = accel;
    setDirectionVector(p5, *(u8 *)(p5 + 0x44));

    v = (accel >> 8) * *(s32 *)(p5 + 8);
    if (v < 0) v += 0xff;
    do { *(s32 *)p5 += v >> 8;
    obj_b1_d = (void *) *(s32 *)(p5 + 0xc); v = (accel >> 8) * (u32) obj_b1_d;
    if (v < 0) v += 0xff;
    *(s32 *)(p5 + 4) += v >> 8;

    obj_2 = *(void **)(s + 0x2C);
    if ((((__repair_record_obj_b1*)obj_2)->field_14 & 1) && !(((__repair_record_obj_b1*)obj_2)->field_14 & 2)) {
        void *obj_b1_a1;
        u8 *r5 = p5 + 0x1C;
        u32 *score;
        score = (u32 *)(g + 0x2CC);
        timer = (*(u8 *)(g + 0x304) - 1) * 12 + (*(u8 *)(g + 0x305) - 1) * 120;
        obj_b1_a1 = (void *) *(u32 *)(gRoomCounterAdjustTable + 4 + timer); *score -= (u32) obj_b1_a1;
        startEffectTimer(r5, 0, D_084E80D8);
    }

    obj_b1 = *(void **)(s + 0x2C);
    ((__repair_record_obj_b1*)obj_b1)->field_6 = 0x1A;
    obj_b1_b1 = *(void **)(s + 0x2C); obj_b1_c=(void *)obj_b1_b1; } while (0);
    *((unsigned short *)((char *)obj_b1_c + 8)) = 0x1A;
    obj_b1_d = *(void **)(s + 0x2C);
    ((__repair_record_obj_b1*)obj_b1_d)->field_14 = 0;

    *(u16 *)v38 = gMainWorkspace.f18C2;
    if (*(s32 *)(p5 + 8) < 0) {
        *(u16 *)(v38 + 2) |= 0x10;
    } else {
        *(u16 *)(v38 + 2) &= 0xFFEF;
    }

    if (stepDelayTimer(p5 + 0x1C, v38) == 0) {
        startEffectTimer(p5 + 0x1C, 0, D_084E80D8);
        obj_b1_b1 = *(void **)(s + 0x2C);
        ((__repair_record_obj_b1*)obj_b1_b1)->field_6 = 0x10;
        obj_b1_b2 = *(void **)(s + 0x2C);
        *((unsigned short *)((char *)obj_b1_b2 + 8)) = 0x10;
    }
    setSpriteScreenPosition(v38, p5);
    if (*(u8 *)((u8 *)&gMainWorkspace + 0x14ED) == 0x88) return;
    spawnVariant2Effect(*(s32 *)p5, *(s32 *)(p5 + 4), 0);
    sub_080C31E0((u32)s, score[9]);
}
