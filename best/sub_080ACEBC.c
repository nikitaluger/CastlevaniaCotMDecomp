/* machine draft (m2c) for agbcc -mthumb-interwork -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 getAngleFromDelta(s32, s32);                         /* extern */
s32 fixedPointDistance(s32, s32);                         /* extern */

struct __rows_sp34_4 { struct { s32 m0; } e[1]; };
void sub_080ACEBC(void *arg0, void *arg1) {
  s32 *__repair_entry_var_r10;
    s32 sp0;
  s32 sp0_web;
    s32 sp4;
    void *sp8;
    u32 spC;
    void *sp10;
    s32 *sp14;
s32 *__repair_phase_sp14;
    s32 *sp18;
    
    u32 sp30;
    void *sp34;
    void *sp38;
    void *sp3C;
    void *sp40;
    void *sp44;
    void *sp48;
    
    s32 *sp50;
    s32 *sp54;

    s32 *var_r10;
    s32 *var_r3;
    s32 *var_r3_2;
    s32 *var_r8;
    s32 *var_r8_2;
    s32 temp_r0_2;
    
    s32 temp_r0_6;
    
s32 __repair_phase_temp_r2_6;
    
    s8 *var_r5_2;
    s8 *var_r5_3;
    s8 *var_r7;
    s8 *var_r7_entry;
    u32 temp_r0;
    
    u32 var_r9;
    u32 var_r9_2;
    void **temp_r4;
    void **var_r4;
    void **var_r4_2;
    void *temp_r0_3;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r2;
    void *temp_r2_2;
    void *temp_r2_3;
    void *temp_r2_4;
    void *temp_r2_5;
    void *temp_r2_7;
    void *temp_r2_8;
    s32 *temp_r3;
    void *temp_r7;
    void *temp;
    void *temp2;

    sp8 = arg1;
    sp10 = (*(s32 **)((s8 *)(*(s32 **)((s8 *)arg1 + 0x14)) + 0x3C));
    temp_r1 = (*(s32 **)((s8 *)arg1 + 0));
    (*(s32 *)((s8 *)arg0 + 0x18)) = (s32) (*(s32 *)((s8 *)temp_r1 + 0x6C));
    (*(s32 *)((s8 *)arg0 + 0x2C)) = (s32) (*(s32 *)((s8 *)temp_r1 + 0x7C));
    temp = (void *) ((0x28) + (s32) arg0);
    var_r7_entry = temp;
    sp4 = 0;
    spC = 0;
    do {
        *var_r7 = 0;
        temp2 = (void *) ((0x18) + (s32) arg0);
        temp_r4 = temp2 + sp4;
        temp_r2 = *temp_r4;
        *(s32 *)(arg0 + 0x1C + sp4) = getAngleFromDelta((*(s32 *)((s8 *)temp_r2 + 0x6C)) - (*(s32 *)((s8 *)arg0 + 0x170)), (*(s32 *)((s8 *)temp_r2 + 0x5C)) - (*(s32 *)((s8 *)arg0 + 0x16C)));
        temp_r2_2 = *temp_r4;
        sp0_web = fixedPointDistance((*(s32 *)((s8 *)arg0 + 0x16C)) - (*(s32 *)((s8 *)temp_r2_2 + 0x5C)), (*(s32 *)((s8 *)arg0 + 0x170)) - (*(s32 *)((s8 *)temp_r2_2 + 0x6C)));
        *(s32 *)(arg0 + 0x20 + sp4) = sp0_web;
        *(s32 *)(arg0 + 0x24 + sp4) = sp0_web;
        sp4 += 0x14;
        temp_r0 = spC + 1;
        spC = temp_r0;
        var_r7 += 0x14;
    } while (temp_r0 <= 1U);
    sp0 = (*(s32 *)((s8 *)(*(s32 **)((s8 *)sp8 + 4)) + 0x8C));
    sp4 = (*(s32 *)((s8 *)(*(s32 **)((s8 *)sp8 + 8)) + 0x8C));
    spC = 0;
    { { do { do { sp38 = arg0 + 0x40; } while (0); } while (0); } }
    temp_r7 = (void *) ((0x44) + (s32) arg0);
    sp3C = temp_r7;
    temp_r0_3 = (void *) ((0x48) + (s32) arg0);
    sp40 = temp_r0_3;
    temp_r1_2 = (void *) ((0x4C) + (s32) arg0);
    sp44 = temp_r1_2;
    temp_r2_3 = (void *) ((0xE0) + (s32) arg0);
    sp48 = temp_r2_3;
    sp34 = (void *) ((0xC) + (s32) sp8);
    temp_r7 += 0xB0;
    temp_r0_3 += 0x9C;
    temp_r1_2 += 0x9C;
    temp_r2_3 += 0xC;
    sp14 = (void *) ((0x170) + (s32) arg0);
    sp18 = (void *) ((0x16C) + (s32) arg0);
    sp4 = 0;
    var_r10 = &sp0;
    do {
        __repair_entry_var_r10 = var_r10;
        /*__repair_loop_weight*/do {do {do { var_r9 = 0; } while (0);} while (0);} while (0);
        sp54 = (void *) ((sp4) + (s32) sp3C);
        var_r8 = (void *) ((sp4) + (s32) sp44);
        var_r3 = (void *) ((sp4) + (s32) sp40);
        var_r4 = sp4 + sp38;
        var_r5_2 = sp4 + (arg0 + 0x50);
        do {
            temp_r2_4 = *(s32 *)(*__repair_entry_var_r10 + ((var_r9 << 2)));
            *var_r5_2 = 1;
            *var_r4 = temp_r2_4;
            do { sp50 = var_r3; } while (0);
            *sp54 = getAngleFromDelta((*(s32 *)((s8 *)temp_r2_4 + 0x7C)) - *sp14, (*(s32 *)((s8 *)temp_r2_4 + 0x6C)) - *sp18);
            temp_r2_5 = *var_r4;
            sp0_web = fixedPointDistance(*sp18 - (*(s32 *)((s8 *)temp_r2_5 + 0x6C)), *sp14 - (*(s32 *)((s8 *)temp_r2_5 + 0x7C)));
            *var_r3 = sp0_web;
            *var_r8 = sp0_web;
            var_r8 += 0x14;
            var_r3 += 0x14;
            var_r4 += 0x14;
            sp54 += 0x14;
            var_r5_2 += 0x14;
            var_r9 += 1;
        } while (var_r9 <= 3U);
        var_r10 += 4;
        do { sp4 += 0x50;
        sp4 = spC + 1;
        spC = sp4; } while (0);
    } while (sp4 <= 1U);
    spC = 0;
    __repair_entry_var_r10 = (void *) ((0x170) + (s32) arg0);
    do {
        __repair_phase_temp_r2_6 = spC * 0x3C;
        do { do { var_r4_2 = sp48 + __repair_phase_temp_r2_6; } while (0); } while (0);
        temp_r3 = (((struct __rows_sp34_4 *)sp34)->e[spC].m0);
        *var_r4_2 = (*(s32 **)((s8 *)temp_r3 + 0x6C));
        *(s32 *)(temp_r7 + __repair_phase_temp_r2_6) = (*(s32 *)((s8 *)temp_r3 + 0x7C));
        *(s32 *)(arg0 + 0x108 + __repair_phase_temp_r2_6) = (*(s32 *)((s8 *)temp_r3 + 0x8C));
        var_r9_2 = 0;
        sp30 = spC + 1;
        var_r8_2 = (void *) ((__repair_phase_temp_r2_6) + (s32) temp_r2_3);
        var_r3_2 = (void *) ((__repair_phase_temp_r2_6) + (s32) temp_r1_2);
        __repair_phase_sp14 = (void *) ((__repair_phase_temp_r2_6) + (s32) temp_r0_3);
        var_r5_3 = __repair_phase_temp_r2_6 + (arg0 + 0xF0);
loop_8:
        *var_r5_3 = 2;
        do { temp_r2_7 = *var_r4_2;
        sp50 = var_r3_2;
        *__repair_phase_sp14 = getAngleFromDelta((*(s32 *)((s8 *)temp_r2_7 + 0x7C)) - *__repair_entry_var_r10, (*(s32 *)((s8 *)temp_r2_7 + 0x6C)) - (*(s32 *)((s8 *)arg0 + 0x16C)));
        temp_r2_8 = *var_r4_2;
        sp0_web = fixedPointDistance((*(s32 *)((s8 *)arg0 + 0x16C)) - (*(s32 *)((s8 *)temp_r2_8 + 0x6C)), *__repair_entry_var_r10 - (*(s32 *)((s8 *)temp_r2_8 + 0x7C)));
        *var_r3_2 = sp0_web; } while (0);
        *var_r8_2 = sp0_web;
        var_r8_2 += 0x14;
        var_r3_2 += 0x14;
        var_r4_2 += 0x14;
        __repair_phase_sp14 += 0x14;
        do { var_r5_3 += 0x14; } while (0);
        var_r9_2 += 1;
        if (var_r9_2 <= 2U) {
            goto loop_8;
        }
        spC = sp30;
    } while (sp30 <= 1U);
    (*(s32 *)((s8 *)arg0 + 0x158)) = (s32) (*(s32 *)((s8 *)sp8 + 0x14));
    (*(s8 *)((s8 *)arg0 + 0x168)) = 3;
    (*(s32 *)((s8 *)arg0 + 0x15C)) = getAngleFromDelta((*(s32 *)((s8 *)sp10 + 0xC)) - (*(s32 *)((s8 *)arg0 + 0x170)), (*(s32 *)((s8 *)sp10 + 8)) - (*(s32 *)((s8 *)arg0 + 0x16C)));
    temp_r0_6 = fixedPointDistance((*(s32 *)((s8 *)arg0 + 0x16C)) - (*(s32 *)((s8 *)sp10 + 8)), (*(s32 *)((s8 *)arg0 + 0x170)) - (*(s32 *)((s8 *)sp10 + 0xC)));
    (*(s32 *)((s8 *)arg0 + 0x160)) = temp_r0_6;
    (*(s32 *)((s8 *)arg0 + 0x164)) = temp_r0_6;
}
