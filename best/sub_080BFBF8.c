/* Partial candidate from function #12884904810 in project #3; rechecked locally. */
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

s32 sub_080BFBD0(s32);                              /* extern */

void sub_080BFBF8(void *arg1) {
    s32 unset_r3;
    s32 temp_ret;
    void *temp_r2;
    s32 temp;

    temp_r2 = M2C_FIELD(arg1, M2C_UNK **, 0x40);
    temp_ret = sub_080BFBD0(((((M2C_FIELD(temp_r2, u8 *, 3) << 8) | M2C_FIELD(temp_r2, u8 *, 2)) << 8) | M2C_FIELD(temp_r2, u8 *, 1)) << 8);
    temp = (s32) (temp_ret | unset_r3);
    M2C_FIELD(SECOND_REG(temp_ret), s32 *, 0x40) = temp;
}
