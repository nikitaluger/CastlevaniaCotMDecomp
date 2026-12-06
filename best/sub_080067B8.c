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

M2C_UNK sub_08006680(s32, s32);                     /* extern */

s32 sub_080067B8(s32 arg0, s32 arg1) {
    s32 temp_r1;
    s32 temp_r2;
    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    void *var_r3;

    var_r4 = (arg1 - arg0) + 1;
    var_r5 = arg0;
    if (arg0 <= arg1) {
        var_r3 = (arg0 * 0x48) + 0x40 + 0x020227EC;
        do {
            temp_r1 = M2C_FIELD(var_r3, s32 *, 4);
            temp_r2 = M2C_FIELD(var_r3, s32 *, 0) + temp_r1;
            M2C_FIELD(var_r3, s32 *, 0) = temp_r2;
            if (temp_r1 < 0) {
                if (temp_r2 <= 0) {
                    var_r0 = 0;
                    goto block_7;
                }
            } else if (temp_r2 > 0xFFFFFF) {
                var_r0 = 0x01000000;
block_7:
                M2C_FIELD(var_r3, s32 *, 0) = var_r0;
                var_r4 -= 1;
            }
            var_r3 += 0x48;
            var_r5 += 1;
        } while (var_r5 <= arg1);
    }
    sub_08006680(arg0, arg1);
    if (var_r4 != 0) {
        return 0;
    }
    return 1;
}
