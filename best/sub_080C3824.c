/* Partial candidate from function #12884904903 in project #3; rechecked locally. */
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

M2C_UNK sub_080C36E0();                             /* extern */

s32 sub_080C3824(u32 arg0, u32 arg1) {
    s32 var_r2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 var_r0;
    u32 var_r1;
    u32 var_r3;
    s32 ret = 0;

    var_r0 = arg0;
    var_r1 = arg1;
    if (var_r1 != 0) {
        var_r3 = 1;
        var_r2 = 0;
        if (var_r0 >= var_r1) {
            while (1) {
                if ((var_r1 < 0x10000000U) && (var_r1 < var_r0)) {
                    var_r1 *= 0x10;
                    var_r3 *= 0x10;
                } else {
                    break;
                }
            }
            while (1) {
                if ((var_r1 < 0x80000000U) && (var_r1 < var_r0)) {
                    var_r1 *= 2;
                    var_r3 *= 2;
                } else {
                    break;
                }
            }
loop_10:
            if (var_r0 >= var_r1) {
                var_r0 -= var_r1;
                var_r2 |= var_r3;
            }
            temp_r4 = var_r1 >> 1;
            if (var_r0 >= temp_r4) {
                var_r0 -= temp_r4;
                var_r2 |= var_r3 >> 1;
            }
            temp_r4_2 = var_r1 >> 2;
            if (var_r0 >= temp_r4_2) {
                var_r0 -= temp_r4_2;
                var_r2 |= var_r3 >> 2;
            }
            temp_r4_3 = var_r1 >> 3;
            if (var_r0 >= temp_r4_3) {
                var_r0 -= temp_r4_3;
                var_r2 |= var_r3 >> 3;
            }
            if (var_r0 != 0) {
                var_r3 = var_r3 >> 4;
                if (var_r3 != 0) {
                    var_r1 = var_r1 >> 4;
                    goto loop_10;
                }
            }
        }
        ret = var_r2; goto done;
    }
    sub_080C36E0();
    ret = 0; goto done;
done:
    return ret;
}
