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

s32 sub_080C31E0(s32, s32);                         /* extern */

void sub_08051D3C(void * arg0_in, void * arg1_in, s32 arg2, s32 arg3_in) {
    void * arg0;
    void * arg1;
    s32 arg3;
    int named_sum;
    s32 sp8;
    s32 spC;
    void *sp10;
    s8 *sp14;
    void *sp18;
    s32 sp1C;
    s32 *var_r10;
    s32 *var_r2;
    s32 *var_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r6;
    s32 var_r7;
    s32 var_r9;
    int temp;
    int temp2;
    arg0 = arg0_in;
    arg1 = arg1_in;
    arg3 = arg3_in;

    spC = 0 - (M2C_FIELD(arg0, s8 *, 0x6C) << 0x11);
    var_r6 = arg2 << 8;
    do { do { M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 0) + spC); } while (0); } while (0);
    temp_r0 = M2C_FIELD(arg1, s32 *, 4) + 0xFFEE0000;
    M2C_FIELD(arg1, s32 *, 0x2C) = temp_r0;
    sp8 = temp_r0;
    sp14 = arg0 + 0x6C;
    sp18 = arg1 + 8;
    sp10 = arg1 + 0x2C;
    sp1C = 4;
    var_r10 = arg1 + 0x30;
    var_r7 = 7;
    var_r9 = 0;
    do {
        *(u8 *)(arg1 + (temp = 8 + sp1C)) = ((s8) M2C_FIELD(arg0, u8 *, 0x6C) * ((var_r9 >> 8) * (sub_080C31E0(var_r6, *(s32 *)0x08671BFC) >> 8))) + M2C_FIELD(arg1, s32 *, 0) + spC;
        temp2 = 0x2C + sp1C;
        *(u8 *)(arg1 + temp2) = ((s32) (sub_080C31E0(((s32)(var_r6 + 0x4000)), *(s32 *)0x08671BFC) * 6) < 0) ? (s32) (sp8 + (sub_080C31E0(((s32)(var_r6 + 0x4000)), *(s32 *)0x08671BFC) * 6)) : (s32) (sp8 - (sub_080C31E0(((s32)(var_r6 + 0x4000)), *(s32 *)0x08671BFC) * 6));
        sp8 = *var_r10;
        var_r6 += 0xE00;
        if (arg3 != 0) {
            var_r9 += 0x30000;
            do { var_r10 += 4; } while (0);
        } else {
            var_r9 += 0x24000;
            do { var_r10 += 4; } while (0);
        }
        sp1C += 4;
        var_r7 -= 1;
    } while (var_r7 >= 0);
    if (arg3 != 0) {
        var_r2 = sp18 + 4;
        var_r3 = sp10 + 4;
        var_r6 = 7;
        do {
            sp1C = *var_r3;
            var_r3 += 4;
            *var_r2 -= *sp14 * ((s32) ((named_sum = sp1C + 0x120000) - M2C_FIELD(arg1, s32 *, 4)) >> 2);
            var_r2 += 4;
            var_r6 -= 1;
        } while (var_r6 >= 0);
    }
}
