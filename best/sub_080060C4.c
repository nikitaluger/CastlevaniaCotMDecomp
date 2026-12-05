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

M2C_UNK sub_080C31F0();            /* extern */

void sub_080060C4(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3) {
    s32 *var_r6;
    s32 temp_r0_2;
    u32 temp_r0;
    u32 var_r4;

    var_r4 = 0;
    temp_r0 = 0x90000U >> 0x10;
    if (temp_r0 > 0U) {
        var_r6 = (s32 *)0x08106DCC;
        do {
            temp_r0_2 = *var_r6;
            if (temp_r0_2 != 0) {
                if (arg0 != 0) {
                    sub_080C31F0(temp_r0_2, arg1, arg2);
                } else {
                    sub_080C31F0(temp_r0_2, arg1);
                }
            }
            var_r6 += 0xC;
            var_r4 += 1;
        } while (var_r4 < temp_r0);
    }
}
