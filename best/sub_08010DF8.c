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

void sub_08010DF8(void *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    u16 temp_r3;
    u16 temp_r3_2;
    u8 temp_r2;
    u8 temp_r6;
    void *temp_r4;

    temp_r2 = M2C_FIELD(arg1, u8 *, 0);
    temp_r6 = 2 & temp_r2;
    if ((temp_r6 == 0) && (temp_r0 = M2C_FIELD(arg1, s32 *, 4) + 1, M2C_FIELD(arg1, s32 *, 4) = temp_r0, (temp_r0 > (s32) M2C_FIELD(arg1, u16 *, 2)))) {
        temp_r4 = arg2 + (M2C_FIELD(arg1, u8 *, 1) * 4);
        temp_r3 = M2C_FIELD(temp_r4, u16 *, 0);
        if (!(0x8000 & temp_r3)) {
            M2C_FIELD(arg1, u16 *, 2) = temp_r3;
            M2C_FIELD(arg1, s32 *, 4) = 1;
            M2C_FIELD(arg1, u8 *, 1) = (u8) (M2C_FIELD(arg1, u8 *, 1) + 1);
            M2C_FIELD(arg0, u16 *, 0x28) = (u16) M2C_FIELD(temp_r4, u16 *, 2);
            return;
        }
        if (!(1 & temp_r2)) {
            M2C_FIELD(arg1, u8 *, 0) = (u8) (2 | temp_r2);
        } else {
            M2C_FIELD(arg1, u8 *, 1) = temp_r6;
            temp_r3_2 = M2C_FIELD(arg2, u16 *, 0);
            if (!(0x8000 & temp_r3_2)) {
                M2C_FIELD(arg1, u16 *, 2) = temp_r3_2;
                M2C_FIELD(arg1, s32 *, 4) = 1;
                M2C_FIELD(arg1, u8 *, 1) = 1U;
                M2C_FIELD(arg0, u16 *, 0x28) = (u16) M2C_FIELD(arg2, u16 *, 2);
            }
        }
    }
}
