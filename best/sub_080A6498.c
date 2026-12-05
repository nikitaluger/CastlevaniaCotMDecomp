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

s32 sub_08005910(s32, s32);                         /* extern */
s8 sub_080147A4(s32, s32);                          /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */
M2C_UNK sub_080C31E8(void *, void *, s32, s32);     /* extern */

typedef struct {
    char pad0[0x22];
    s16 m22;
    char pad24[0x18];
    void *m3C;
    char pad40[0xC];
    u8 m4C;
    char pad4D[0xF];
    s32 m5C;
    char pad60[0xC];
    s32 m6C;
} Rec_sub_080A6498_arg0;
typedef struct {
    char pad0[0xEE];
    s8 mEE;
    char padEF[0x39];
    s32 m128;
    s32 m12C;
} Rec_sub_080A6498_temp_r3;
typedef struct {
    char pad0[0x90];
    s32 m90;
    s32 m94;
    char pad98[0x50];
    s32 mE8;
} Rec_sub_080A6498_temp_r6;

void sub_080A6498(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s8 temp_r0_3;
    void *temp_r3;
    void *temp_r6;

    temp_r3 = (((Rec_sub_080A6498_arg0 *) arg0)->m3C);
    temp_r6 = temp_r3 + 0x48;
    temp_r0 = (((Rec_sub_080A6498_temp_r3 *) temp_r3)->m12C) + 1;
    (((Rec_sub_080A6498_temp_r3 *) temp_r3)->m12C) = temp_r0;
    if (temp_r0 == 6) {
        (((Rec_sub_080A6498_temp_r3 *) temp_r3)->m12C) = 0;
        temp_r0_2 = (((Rec_sub_080A6498_temp_r3 *) temp_r3)->m128) + 1;
        (((Rec_sub_080A6498_temp_r3 *) temp_r3)->m128) = temp_r0_2;
        if (temp_r0_2 == 4) {
            (((Rec_sub_080A6498_temp_r3 *) temp_r3)->m128) = 0;
        }
        (((Rec_sub_080A6498_temp_r3 *) temp_r3)->mEE) = (s8) *(s32 *)(0x08102064 + ((((Rec_sub_080A6498_temp_r3 *) temp_r3)->m128) * 4));
    }
    if (M2C_FIELD((((((Rec_sub_080A6498_arg0 *) arg0)->m22) * 2) + arg0), u8 *, 0x19) == 0x48) {
        (((Rec_sub_080A6498_temp_r6 *) temp_r6)->mE8) = sub_08005910(*(s32 *)0x02027740 - ((((Rec_sub_080A6498_temp_r6 *) temp_r6)->m94) + (((Rec_sub_080A6498_arg0 *) arg0)->m6C)), *(s32 *)0x0202773C - ((((Rec_sub_080A6498_temp_r6 *) temp_r6)->m90) + (((Rec_sub_080A6498_arg0 *) arg0)->m5C)));
        temp_r1 = (((Rec_sub_080A6498_arg0 *) arg0)->m4C) * 8;
        temp_r0_3 = sub_080147A4(*(s32 *)(0x08102084 + temp_r1), *(s32 *)(0x08102088 + temp_r1));
        if (temp_r0_3 != 0) {
            M2C_FIELD((((((Rec_sub_080A6498_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x17) = 0;
            sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0, *(s32 *)0x08671BD8);
            return;
        }
        M2C_FIELD((((((Rec_sub_080A6498_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = temp_r0_3;
        sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
    }
}
