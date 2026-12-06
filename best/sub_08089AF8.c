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

M2C_UNK sub_08003A6C(void *, s32, s32);             /* extern */
M2C_UNK sub_08005E80(s32);                          /* extern */
M2C_UNK sub_0806D588(s32, void *);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_08089AF8(void *arg0) {
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r8;
    s8 temp_r2;
    u8 temp_r0_3;
    void *temp_r0;
    void *temp_r1;

    temp_r1 = M2C_FIELD(arg0, M2C_UNK **, 0x6C);
    temp_r0 = temp_r1 + 4;
    temp_r8 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x2C) - 1;
    M2C_FIELD(temp_r0, s32 *, 0x2C) = temp_r0_2;
    temp_r2 = 2 & temp_r0_2;
    if (temp_r2 != 0) {
        temp_r0_3 = M2C_FIELD(temp_r1, u8 *, 0x34);
        if ((u32) temp_r0_3 <= 0xFU) {
            M2C_FIELD(temp_r1, u8 *, 0x34) = (u8) (temp_r0_3 + 1);
        }
        *(s8 *)0x020232F8 = 0x31;
        *(s8 *)0x020232FA = 0x1F;
        if (M2C_FIELD(temp_r0, s32 *, 0x2C) == 1) {
            *(s8 *)0x020232F0 = 0;
            *(s8 *)0x020232F4 = 0;
            *(s8 *)0x020232F2 = 0xF8;
            *(s8 *)0x020232F6 = 0xA0;
        } else {
            *(s8 *)0x020232F0 = (s8) (0xA0 - M2C_FIELD(temp_r1, u8 *, 0x34));
            *(s8 *)0x020232F4 = 0;
            *(s8 *)0x020232F2 = (s8) (M2C_FIELD(temp_r1, u8 *, 0x34) + 0xA0);
            *(s8 *)0x020232F6 = 0x80;
        }
    } else {
        *(s8 *)0x020232F0 = temp_r2;
        *(s8 *)0x020232F4 = temp_r2;
        *(s8 *)0x020232F2 = temp_r2;
        *(s8 *)0x020232F6 = temp_r2;
    }
    temp_r4 = M2C_FIELD(temp_r0, s32 *, 0x2C);
    if (temp_r4 == 0) {
        sub_08003A6C(temp_r0 + 0x1C, 0, 0x08507DD0);
        sub_08005E80(0x19B);
        M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = (s8) temp_r4;
        sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
    }
    sub_0806D588(temp_r8, temp_r0);
}
