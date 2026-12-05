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

M2C_UNK sub_08003740(s32, s32);                     /* extern */
M2C_UNK sub_08003A6C(s32, s32, s32);                /* extern */
M2C_UNK sub_0806D588(s32, void *);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_0808A1E8(void *arg0) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6;
    void *temp_r7;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x6C);
    temp_r7 = temp_r4 + 4;
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x38);
    if (M2C_FIELD((void *)0x02025FF0, s32 *, 0x14) == 6) {
        temp_r4_2 = temp_r4 + 0x20;
        sub_08003A6C(temp_r4_2, 0, 0x0850643C);
        sub_08003740(temp_r4_2, temp_r6);
        M2C_FIELD(temp_r7, s32 *, 0x2C) = 0x40;
        M2C_FIELD((void *)0x02025FF0, s32 *, 0x1C) = 0x10;
        M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
        sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
    }
    sub_0806D588(temp_r6, temp_r7);
}
