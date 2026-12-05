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

M2C_UNK sub_08003740(s32, void *);                  /* extern */
M2C_UNK sub_08005E80(s32);                          /* extern */
s32 sub_0806D450(void *, void *, void *);           /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */

void sub_080835A4(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    void *temp_r4;
    void *temp_r6;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x6C);
    temp_r4 = temp_r0 + 4;
    temp_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x38);
    if ((sub_0806D450(arg0, temp_r6, temp_r4) > 0) || (M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) - 1), M2C_FIELD(temp_r6, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x14) + 0x18000), (M2C_FIELD(temp_r4, s32 *, 0x10) == 0))) {
        sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
        return;
    }
    M2C_FIELD(temp_r6, u16 *, 0) = (u16) *(u16 *)0x020278B2;
    sub_08003740(temp_r0 + 0x20, temp_r6);
    temp_r0_2 = M2C_FIELD(temp_r4, s32 *, 0x14) - 1;
    M2C_FIELD(temp_r4, s32 *, 0x14) = temp_r0_2;
    if (temp_r0_2 == 0) {
        sub_08005E80(0x162);
        M2C_FIELD(temp_r4, s32 *, 0x14) = 0x14;
    }
    if ((*(u8 *)0x0202772A == 0x1C) || ((*(u8 *)0x020274DD == 0) && (M2C_FIELD((void *)0x02025FF0, s32 *, 0x10) != 0))) {
        sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
    }
}
