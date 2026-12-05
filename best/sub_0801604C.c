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

void sub_0801604C(void *arg0) {
    s32 var_r0;
    s32 var_r0_2;
    u16 temp_r1;

    M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), u16 *, 0) = (u16) M2C_FIELD(arg0, u16 *, 2);
    temp_r1 = M2C_FIELD(arg0, u16 *, 2);
    if (0xF0 & temp_r1) {
        var_r0 = 0x60 & temp_r1;
        if (var_r0 != 0) {
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - (M2C_FIELD(arg0, s32 *, 4) + M2C_FIELD(arg0, s32 *, 0x14)));
            var_r0_2 = 0;
        } else {
            goto block_5;
        }
    } else {
        var_r0 = M2C_FIELD(arg0, s32 *, 0xC) - (M2C_FIELD(arg0, s32 *, 4) + M2C_FIELD(arg0, s32 *, 0x14));
block_5:
        M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), s32 *, 4) = var_r0;
        var_r0_2 = M2C_FIELD(arg0, s32 *, 0x10) - (M2C_FIELD(arg0, s32 *, 8) + M2C_FIELD(arg0, s32 *, 0x18));
    }
    M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), s32 *, 8) = var_r0_2;
    M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), s32 *, 0x10) = 0;
    M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x1C), s32 *, 0xC) = 0;
}
