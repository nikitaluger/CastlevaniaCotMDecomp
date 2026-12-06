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

M2C_UNK sub_08003740(s32);                          /* extern */
M2C_UNK sub_0806D2F8(void *, u16 *);                /* extern */
s32 sub_0806D518(void *, u16 *, void *);            /* extern */
M2C_UNK sub_0806D588(u16 *, void *);                /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */
s32 sub_080C364C(s32, s32);                         /* extern */

void sub_0807477C(void *arg0) {
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r4_2;
    u16 *temp_r1;
    void *temp_r0;
    void *temp_r5;
    void *temp_r7;

    temp_r0 = M2C_FIELD(arg0, M2C_UNK **, 0x6C);
    temp_r5 = temp_r0 + 4;
    temp_r1 = M2C_FIELD(arg0, u16 **, 0x38);
    if (sub_0806D518(arg0, temp_r1, temp_r5) == 0) {
        *temp_r1 = *(u16 *)0x020278B2;
        sub_08003740(temp_r0 + 0x20);
        temp_r7 = M2C_FIELD(temp_r5, M2C_UNK **, 0x4C);
        if ((M2C_FIELD(temp_r7, u8 *, 1) != M2C_FIELD(temp_r0, u8 *, 0x54)) || (temp_r0_2 = M2C_FIELD(temp_r5, s32 *, 0x10) - 1, M2C_FIELD(temp_r5, s32 *, 0x10) = temp_r0_2, (temp_r0_2 == 0))) {
            M2C_FIELD(M2C_FIELD(temp_r5, M2C_UNK **, 0x2C), s8 *, 1) = 0;
            M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
            sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
            return;
        }
        temp_r4 = M2C_FIELD(temp_r0, s32 *, 4);
        M2C_FIELD(temp_r0, s32 *, 4) = (s32) (temp_r4 + sub_080C364C(M2C_FIELD(temp_r7, s32 *, 0xC) - temp_r4, 0x14));
        temp_r4_2 = M2C_FIELD(temp_r5, s32 *, 4);
        M2C_FIELD(temp_r5, s32 *, 4) = (s32) (temp_r4_2 + sub_080C364C(M2C_FIELD(temp_r7, s32 *, 0x10) - temp_r4_2, 0x14));
        sub_0806D588(temp_r1, temp_r5);
        if ((*(u8 *)0x0202772A == 0x1C) || ((*(u8 *)0x020274DD == 0) && (M2C_FIELD((void *)0x02025FF0, s32 *, 0x10) != 0))) {
            sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
            return;
        }
        sub_0806D2F8(arg0, temp_r1);
    }
}
