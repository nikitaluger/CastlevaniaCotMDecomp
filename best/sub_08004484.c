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

s32 sub_080C36E4(s32, s16);                         /* extern */

void sub_08004484(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r4_4;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_r2;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r2_4;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r4;
    s32 var_r5;
    s32 var_r5_2;
    u16 *temp_r6;
    u16 temp_r1;
    u16 var_r0;
    u16 var_r0_2;
    u16 var_r10;
    u16 var_r10_2;

    sp0 = arg1;
    sp4 = arg3;
    if (!(0x100 & M2C_FIELD(arg0, u16 *, 0))) {
        s32 sp30_arm;
        s32 sp2C_arm;
        sp14 = M2C_FIELD(arg0, s32 *, 0x14);
        sp18 = M2C_FIELD(arg0, s32 *, 4);
        temp_r1 = M2C_FIELD(arg0, u16 *, 2);
        if (0x4000 & temp_r1) {
            sp1C = 5;
            sp20 = 6;
            if (0x8000 & temp_r1) {
                var_r4 = 4;
                goto block_31;
            }
        } else {
            sp1C = 6;
            sp20 = 6;
            if (0x8000 & temp_r1) {
                var_r4 = 5;
block_31:
                sp20 = var_r4;
            }
        }
        var_r3 = arg2;
        sp28 = M2C_FIELD(arg0, s32 *, 0xC);
loop_55:
        if (var_r3 <= arg4) {
            sp24 = (s32) (0x20 & var_r3) >> sp20;
            var_r2 = var_r3 >> 2;
            if (!(M2C_FIELD(arg0, u16 *, 0) & 0x200)) {
                var_r10 = 0;
                if ((var_r2 >= 0) && (var_r2 < (s32) M2C_FIELD(arg0, s16 *, 0x12))) {
                    var_r10 = 1;
                }
            } else {
                var_r10 = 1;
                temp_r4 = M2C_FIELD(arg0, s16 *, 0x12);
                sp30_arm = var_r3;
                var_r2 = sub_080C36E4(var_r2, temp_r4);
                if (var_r2 < 0) {
                    var_r2 += temp_r4;
                }
            }
            temp_r8 = sp28 + (M2C_FIELD(arg0, s16 *, 0x10) * var_r2 * 2);
            var_r5 = sp0;
            sp2C_arm = var_r3 + 1;
            if (var_r5 <= sp4) {
                temp_r9 = (var_r3 & 3) * 8;
                do {
                    temp_r6 = sp14 + ((sp24 + ((s32) (0x20 & var_r5) >> sp1C)) << 0xB) + ((var_r3 & 0x1F) << 6) + ((var_r5 & 0x1F) * 2);
                    if (var_r10 == 0) {
                        *temp_r6 = var_r10;
                    } else {
                        temp_r2 = var_r5 >> 2;
                        if (M2C_FIELD(arg0, u16 *, 0) & 0x400) {
                            temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x10);
                            sp30_arm = var_r3;
                            var_r2_2 = sub_080C36E4(temp_r2, temp_r4_2);
                            if (var_r2_2 < 0) {
                                var_r2_2 += temp_r4_2;
                            }
                            var_r0 = *(u16 *)(((var_r5 & 3) * 2) + ((*(s32 *)((var_r2_2 * 2) + temp_r8) << 5) + sp18 + temp_r9));
                        } else if ((temp_r2 >= 0) && (temp_r2 < (s32) M2C_FIELD(arg0, s16 *, 0x10))) {
                            var_r0 = *(u16 *)(((var_r5 & 3) * 2) + ((*(s32 *)((temp_r2 * 2) + temp_r8) << 5) + sp18 + temp_r9));
                        } else {
                            var_r0 = 0;
                        }
                        *temp_r6 = var_r0;
                    }
                    var_r5 += 1;
                } while (var_r5 <= sp4);
            }
            var_r3 = sp2C_arm;
            goto loop_55;
        }
        return;
    }
    temp_r1_2 = 0x10 << ((u16) M2C_FIELD(arg0, u16 *, 2) >> 0xE);
    spC = temp_r1_2;
    sp8 = temp_r1_2 - 1;
    sp10 = M2C_FIELD(arg0, s32 *, 4);
    var_r3_2 = arg2;
    if (var_r3_2 > arg4) {
        return;
    }
loop_4:
    var_r2_3 = var_r3_2 >> 2;
    if (M2C_FIELD(arg0, u16 *, 0) & 0x200) {
        temp_r4_3 = M2C_FIELD(arg0, s16 *, 0x12);
        sp30 = var_r3_2;
        var_r2_3 = sub_080C36E4(var_r2_3, temp_r4_3);
        if (var_r2_3 < 0) {
            var_r2_3 += temp_r4_3;
        }
        var_r10_2 = 1;
    } else {
        var_r10_2 = 0;
        if ((var_r2_3 >= 0) && (var_r2_3 < (s32) M2C_FIELD(arg0, s16 *, 0x12))) {
            var_r10_2 = 1;
        }
    }
    temp_r8_2 = M2C_FIELD(arg0, s32 *, 0xC) + (M2C_FIELD(arg0, s16 *, 0x10) * var_r2_3 * 2);
    temp_r9_2 = M2C_FIELD(arg0, s32 *, 0x14) + (spC * (var_r3_2 & sp8));
    var_r5_2 = sp0;
    sp2C = var_r3_2 + 1;
    if (var_r5_2 <= sp4) {
        var_r3_3 = (var_r3_2 & 3) * 4;
        do {
            var_r0_2 = var_r10_2;
            if (var_r0_2 != 0) {
                temp_r2_2 = var_r5_2 >> 2;
                if (M2C_FIELD(arg0, u16 *, 0) & 0x400) {
                    temp_r4_4 = M2C_FIELD(arg0, s16 *, 0x10);
                    sp30 = var_r3_3;
                    var_r2_4 = sub_080C36E4(temp_r2_2, temp_r4_4);
                    if (var_r2_4 < 0) {
                        var_r2_4 += temp_r4_4;
                    }
                    var_r0_2 = *(u16 *)(var_r3_3 + ((*(s32 *)((var_r2_4 * 2) + temp_r8_2) * 0x10) + sp10) + (var_r5_2 & 3));
                } else if ((temp_r2_2 >= 0) && (temp_r2_2 < (s32) M2C_FIELD(arg0, s16 *, 0x10))) {
                    var_r0_2 = *(u16 *)(var_r3_3 + ((*(s32 *)((temp_r2_2 * 2) + temp_r8_2) * 0x10) + sp10) + (var_r5_2 & 3));
                } else {
                    var_r0_2 = 0;
                }
            }
            *(s32 *)(temp_r9_2 + (var_r5_2 & sp8)) = var_r0_2;
            var_r5_2 += 2;
        } while (var_r5_2 <= sp4);
    }
    var_r3_2 = sp2C;
    if (var_r3_2 <= arg4) {
        goto loop_4;
    }
}
