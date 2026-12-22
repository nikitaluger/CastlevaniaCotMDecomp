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

s32 sub_08005820(s32);                              /* extern */
s32 sub_0800583C();                              /* extern */
M2C_UNK sub_0805D92C(s32, s32, u16);                /* extern */
M2C_UNK spawnEffectAt(s32, s32, s32);                /* extern */
M2C_UNK sub_080918B0(s32, s32, s32, s32);           /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */
s32 sub_080C36E4(s32, s32);                         /* extern */

typedef struct {
    char pad0[0x22];
    s16 m22;
    char pad24[0x18];
    void *m3C;
    char pad40[0x6C];
    void *mAC;
} Rec_sub_08091414_arg0;
typedef struct {
    u16 m0;
    char pad2[0x2];
    void *m4;
} Rec_sub_08091414_temp_r7;
typedef struct {
    char pad0[0x4];
    s32 m4;
    s32 m8;
} Rec_sub_08091414_temp_r5;
typedef struct {
    char pad0[0x8];
    s16 m8;
} Rec_sub_08091414_sp0;

void sub_08091414(void *arg0) {
    s32 sp0[2];
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r6_2;
    s32 temp_r7_2;
    s32 var_r2;
    u8 temp_r0;
    void *temp_r5;
    void *temp_r7;
    u32 temp;

    {
    temp_r7 = (((Rec_sub_08091414_arg0 *) arg0)->mAC);
    temp_r5 = (((Rec_sub_08091414_arg0 *) arg0)->m3C);
    do { var_r2 = M2C_FIELD((((Rec_sub_08091414_temp_r7 *) temp_r7)->m4), u16 *, 6); temp = (u32) ((u16) var_r2); } while (0);
    }
    if (temp <= 4U) {
        temp_r0 = *(u8 *)0x02025640;
        if ((temp_r0 != 0) && (((u16) var_r2) == *(s32 *)(0x081005C4 + ((temp_r0 - 1) * 2))) && ((*(s16 *)0x020253F4 != 1) || ((u16) *(u8 *)0x02025640 != 1))) {
            var_r2 = 6;
        }
    }
    sub_0805D92C((((Rec_sub_08091414_temp_r5 *) temp_r5)->m4), (((Rec_sub_08091414_temp_r5 *) temp_r5)->m8) + 0xFFF00000, ((u16) var_r2));
    (((Rec_sub_08091414_sp0 *) sp0)->m8) = 0;
    (((Rec_sub_08091414_temp_r7 *) temp_r7)->m0) = (u16) (4 | (((Rec_sub_08091414_temp_r7 *) temp_r7)->m0));
    temp_r7_2 = (((Rec_sub_08091414_temp_r5 *) temp_r5)->m4) + sub_0800583C(0x40000);
    spawnEffectAt(temp_r7_2, (((Rec_sub_08091414_temp_r5 *) temp_r5)->m8) + sub_0800583C(), 8);
    temp_r6_2 = (((Rec_sub_08091414_temp_r5 *) temp_r5)->m4) + sub_0800583C(0xC0000);
    temp_r7_2 = (((Rec_sub_08091414_temp_r5 *) temp_r5)->m8) + sub_0800583C(0xC0000) + 0xFFF00000;
    temp_r4 = (sub_080C36E4(*(s32 *)0x02027888, 5) - 2) << 0xE;
    temp_r3 = 0x8000 - sub_08005820(0x20000);
    sp0[0] = 0x16C1;
    sp0[1] = 0;
    sub_080918B0(temp_r6_2, temp_r7_2, temp_r4, temp_r3);
    M2C_FIELD((((((Rec_sub_08091414_arg0 *) arg0)->m22) * 2) + arg0), u8 *, 0x19) = (u8) (((Rec_sub_08091414_sp0 *) sp0)->m8);
    sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
}
