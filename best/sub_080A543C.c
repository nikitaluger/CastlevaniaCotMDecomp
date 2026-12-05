/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce */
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

M2C_UNK sub_080A5714(void *, s32, s32);             /* extern */
s32 sub_080C2F24(s16, s32);                         /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */

void sub_080A543C(void *arg0) {
    s16 temp_r1;
    s32 var_r2;
    u16 *reg;

    if (sub_080C2F24(M2C_FIELD(arg0, s16 *, 0x22), 2) == 0) {
        sub_080A5714(arg0, M2C_FIELD(arg0, s32 *, 0x4C), M2C_FIELD(arg0, s32 *, 0x5C));
    }
    reg = (u16 *)0x03000830;
    reg[2] = 0x3F40;
    temp_r1 = M2C_FIELD(arg0, s16 *, 0x22);
    if ((s32) temp_r1 > 0x3C) {
        var_r2 = (s32) (temp_r1 - 0x3C) >> 1;
    } else {
        var_r2 = 0;
    }
    reg[3] = (s16) ((var_r2 << 8) | (0x10 - var_r2));
    if (var_r2 == 0x10) {
        sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
    }
}
