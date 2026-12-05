/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce, tried by autopilot */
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

M2C_UNK sub_08004484();        /* extern */

void sub_08004314(void *arg0, M2C_UNK arg3) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s16 temp_r0_2;
    s16 temp_r1;
    s16 temp_r2;
    s16 temp_r2_2;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r10;
    s32 var_r12;
    s32 var_r1;
    s32 var_r2;
    s32 var_r3;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;

    temp_r6 = M2C_FIELD(arg0, s32 *, 0x18) + 0x8000;
    temp_r0 = temp_r6 >> 0x10;
    sp4 = temp_r0;
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x1C) + 0x8000;
    sp8 = temp_r5 >> 0x10;
    temp_r2 = M2C_FIELD(arg0, s16 *, 0x3C);
    if ((temp_r0 == temp_r2) && (sp8 == M2C_FIELD(arg0, s16 *, 0x3E))) {
        return;
    }
    temp_r2_2 = M2C_FIELD(arg0, s16 *, 0x20);
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x22);
    var_r8 = temp_r6 >> 0x13;
    spC = temp_r5 >> 0x13;
    var_r9 = (s32) ((sp4 + temp_r2_2) - 1) >> 3;
    sp10 = (s32) ((sp8 + temp_r3) - 1) >> 3;
    var_r10 = (s32) ((u16) M2C_FIELD(arg0, s16 *, 0x3C) << 0x10) >> 0x13;
    sp14 = (s32) ((u16) M2C_FIELD(arg0, s16 *, 0x3E) << 0x10) >> 0x13;
    var_r12 = (s32) ((temp_r2_2 + temp_r2) - 1) >> 3;
    sp18 = (s32) ((M2C_FIELD(arg0, s16 *, 0x3E) + temp_r3) - 1) >> 3;
    if (0x100 & M2C_FIELD(arg0, u16 *, 0)) {
        var_r8 &= ~1;
        var_r9 &= ~1;
        var_r10 &= ~1;
        var_r12 &= ~1;
        var_r0 = 2;
    } else {
        var_r0 = 1;
    }
    temp_r1 = M2C_FIELD(arg0, s16 *, 0x3C);
    if (sp4 != temp_r1) {
        if (sp4 < (s32) temp_r1) {
            var_r2 = var_r8;
            var_r3 = var_r10 - var_r0;
        } else {
            var_r2 = var_r12 + var_r0;
            var_r3 = var_r9;
        }
        var_r7 = spC;
        var_r1 = sp10;
    } else {
        var_r1 = 0;
        var_r7 = 0;
        var_r3 = 0;
        var_r2 = 0;
    }
    sp1C = var_r8;
    sp20 = var_r9;
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x3E);
    if (sp8 != temp_r0_2) {
        if (sp8 < (s32) temp_r0_2) {
            var_r7 = sp14;
            var_r1 = sp10;
            var_r6 = spC;
            var_r5 = var_r7 - 1;
        } else {
            var_r7 = spC;
            var_r1 = sp18;
            var_r6 = var_r1 + 1;
            var_r5 = sp10;
        }
    } else {
        var_r5 = 0;
        var_r6 = 0;
    }
    if (((var_r8 != var_r10) || (var_r9 != var_r12)) && (var_r2 <= var_r3) && ((s32) (var_r3 - var_r2) <= 0x1D)) {
        sp0 = var_r1;
        sub_08004484(arg0, var_r2, var_r7);
    }
    if (((spC != sp14) || (sp10 != sp18)) && (var_r6 <= var_r5) && ((s32) (var_r5 - var_r6) <= 0x13)) {
        sp0 = var_r5;
        sub_08004484(arg0, sp1C, var_r6, sp20);
    }
    M2C_FIELD(arg0, s16 *, 0x3C) = (s16) M2C_FIELD(&sp0, u16 *, 4);
    M2C_FIELD(arg0, s16 *, 0x3E) = (s16) M2C_FIELD(&sp0, u16 *, 8);
}
