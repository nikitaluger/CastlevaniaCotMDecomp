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

void *sub_0805FAEC(s32, s32);                       /* extern */

void sub_080B73AC(void *arg0, s8 arg1) {
    s8 var_r1;
    void *temp_r0;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    temp_r0 = sub_0805FAEC(*(s32 *)0x02027860, 0x1C8);
    if (temp_r0 != NULL) {
        M2C_FIELD(temp_r0, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r4, s32 *, 8);
        M2C_FIELD(temp_r0, s32 *, 0x5C) = (s32) (M2C_FIELD(temp_r4, s32 *, 0xC) + 0xFFEA0000);
        var_r1 = -1;
        if (0x10 & M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x38), u16 *, 2)) {
            var_r1 = 1;
        }
        M2C_FIELD(temp_r0, s8 *, 0x6C) = var_r1;
        M2C_FIELD((temp_r0 + 0x6C), s8 *, 4) = arg1;
    }
}
