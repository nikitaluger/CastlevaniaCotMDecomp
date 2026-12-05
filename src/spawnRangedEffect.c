struct Ws521 {
    u8 _0[0x174C];
    s32 field;
};
extern struct Ws521 D_02025FF0;
extern s32 effectGfxAvailable(u16);
extern void *sub_0805FAEC(s32, s32);
extern u32 nextRandomWord(void);
extern u32 scaleByRandom(u32);

void spawnRangedEffect(u8 *actor)
{
    u8 __repair_narrow_0;
    u8 *ref;
    u8 *p;
u8 *__repair_phase_p;
    s32 a;
    s32 a_b1;
    s32 diff;
    s32 sum;
    s32 i;
    u8 *node;
    u8 *flagPtr;
    s32 t;
    s32 g;
    s32 g2;
    s32 lo;
    s32 hi;
s32 __repair_phase_d;
    s32 r3;
    s32 x;
s32 __repair_phase_x;
    s32 y;
s32 __repair_phase_y;
    s32 z;
    s32 choice;

    i = 0;
    r3 = 0;
    { ref = *(u8 **)(actor + 0xAC); }
    if (effectGfxAvailable(0x33) != 0)
        return;
    p = *(u8 **)(ref + 4);
    a = (s32)*(s16 *)(p + 0);
    diff = (a << 16) - (((s32)*(u16 *)(p + 6)) << 16);
    sum = (a << 16) + (((s32)*(u16 *)(p + 6)) << 16);

    g = D_02025FF0.field;
    if (g <= diff) {
        *(u8 *)(actor + 0x3C) = 1;
        return;
    }
    if (g >= sum) {
        *(u8 *)(actor + 0x3C) = 1;
        return;
    }

    { { { { node = *(u8 **)(actor + 0x30); } }
    if (node != NULL) {
        do {
            i++;
            node = *(u8 **)(node + 0x2C);
        } while (node != NULL);
    }
    if (i > 2)
        return;

    { { flagPtr = actor + 0x3C; } }
    t = *flagPtr - 1;
    *flagPtr = t;
    if ((s8)t != 0)
        return;

    *flagPtr = 0x5A; }
    { node = sub_0805FAEC((s32)actor, 0x147); }
    if (node == NULL)
        return;

    g2 = D_02025FF0.field;
    lo = g2 - 0x700000; }
    if (lo < diff)
        lo = diff;
    hi = g2 + 0x700000;
    if (hi > sum)
        hi = sum;
    a_b1 = g2 - lo;
    if (a_b1 <= 0x37FFFF) {
        r3 = 1;
    } else {
        __repair_phase_d = hi - D_02025FF0.field;
        if (__repair_phase_d <= 0x37FFFF) {
            r3 = 1;
            r3 = -r3;
        }
        if (r3 == 0) {
            r3 = (s32)(nextRandomWord() & 1);
            if (r3 == 0) {
                r3 = 1;
                r3 = -r3;
            }
        }
    }

    if (r3 != 1)
        goto path_b;

    x = hi - D_02025FF0.field - 0x380000;
    y = (s32)scaleByRandom((u32)x);
    *(s32 *)(node + 0x4C) = y + D_02025FF0.field + 0x380000;
    goto common;

path_b:
    __repair_phase_x = (D_02025FF0.field - lo) + (-0x380000);
    __repair_phase_y = (s32)scaleByRandom((u32)__repair_phase_x);
    z = D_02025FF0.field - __repair_phase_y - 0x380000;
    *(s32 *)(node + 0x4C) = z;

common:
    __repair_phase_p = *(u8 **)(ref + 4);
    { u16 h = *(u16 *)(__repair_phase_p + 2); choice = h | 7; }
    *(s32 *)(node + 0x5C) = choice << 16;
}
