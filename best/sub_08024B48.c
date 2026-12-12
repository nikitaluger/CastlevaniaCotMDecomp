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

M2C_UNK sub_0800168C(void *, s32, s32, s32);        /* extern */
void *sub_0800355C();                               /* extern */
M2C_UNK sub_0801131C(void *, s32, s32);             /* extern */
M2C_UNK sub_08011368(void *, s32, s16, s32);        /* extern */
s16 sub_08013C2C(s16);                              /* extern */
M2C_UNK sub_0801468C(void *, u16);                  /* extern */
M2C_UNK sub_080146D0(void *, u16, s32);             /* extern */
s32 sub_080147D4(u16);                              /* extern */
void *sub_08016190();                               /* extern */
M2C_UNK sub_080C31E0(void *, M2C_UNK *);            /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */
extern M2C_UNK sub_08024E2C;

typedef struct {
    char pad0[0x2];
    u16 m2;
    char pad4[0x1E];
    s16 m22;
    void *m24;
    char pad28[0x10];
    void *m38;
    void *m3C;
    char pad40[0xC];
    s16 m4C;
    char pad4E[0x6];
    s16 m54;
    char pad56[0x6];
    u16 m5C;
    char pad5E[0x6];
    u16 m64;
    char pad66[0x6];
    s32 m6C;
} Rec_sub_08024B48_arg0;
typedef struct {
    char pad0[0x8];
    s32 m8;
    s32 mC;
    char pad10[0x8];
    s32 m18;
    u16 m1C;
    char pad1E[0x4];
    s16 m22;
    void *m24;
    void *m28;
} Rec_sub_08024B48_temp_r0_2;
typedef struct {
    char pad0[0x1];
    s8 m1;
} Rec_sub_08024B48_temp_r0_4;
typedef struct {
    char pad0[0x10];
    void *m10;
    s16 m14;
} Rec_sub_08024B48_temp_r1_2;
typedef struct {
    u16 m0;
    char pad2[0x12];
    s32 m14;
    s32 m18;
    s32 m1C;
} Rec_sub_08024B48_temp_r0;

void sub_08024B48(void *arg0) {
    s16 temp_r0_3;
    s32 temp_r1;
    u16 temp_r2;
    u16 temp_r7;
    u16 var_r1;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_4;
    void *temp_r1_2;

    temp_r0 = sub_0800355C();
    if ((temp_r0 == NULL) || ((((Rec_sub_08024B48_arg0 *) arg0)->m38) = temp_r0, sub_0800168C(arg0, 0, 0x48, 0), temp_r0_2 = (((Rec_sub_08024B48_arg0 *) arg0)->m3C), (temp_r0_2 == NULL)) || (temp_r1 = temp_r0_2 + 0x34, (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m24) = (M2C_UNK *) (((Rec_sub_08024B48_arg0 *) arg0)->m24), (((Rec_sub_08024B48_arg0 *) arg0)->m24) = &sub_08024E2C, (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m1C) = (u16) (((Rec_sub_08024B48_arg0 *) arg0)->m64), (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m18) = 1, (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m8) = (s32) ((((Rec_sub_08024B48_arg0 *) arg0)->m4C) << 0x10), (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->mC) = (s32) ((((Rec_sub_08024B48_arg0 *) arg0)->m54) << 0x10), temp_r0_3 = sub_08013C2C((s16) (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m1C)), (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m22) = temp_r0_3, ((s32) (temp_r0_3 << 0x10) < 0)) || (sub_0801131C(temp_r0, temp_r1, ((s16) (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m1C) * 0xC) + 0x080CD400), temp_r0_4 = sub_08016190(), (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28) = temp_r0_4, (temp_r0_4 == NULL))) {
        sub_080C31E0(arg0, (((Rec_sub_08024B48_arg0 *) arg0)->m24));
        return;
    }
    (((Rec_sub_08024B48_temp_r0_4 *) temp_r0_4)->m1) = 0;
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), s8 *, 2) = 8;
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), s8 *, 3) = 1;
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), u16 *, 4) = (u16) M2C_FIELD((((s16) (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m1C) * 0x28) + 0x080CBDD0), u16 *, 4);
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), u16 *, 6) = (u16) M2C_FIELD((void *)0x080CE8BC, u16 *, 0);
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), u16 *, 8) = (u16) M2C_FIELD((void *)0x080CE8BC, u16 *, 2);
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), u16 *, 0xA) = (u16) M2C_FIELD((void *)0x080CE8BC, u16 *, 4);
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), u16 *, 0xC) = (u16) M2C_FIELD((void *)0x080CE8BC, u16 *, 6);
    M2C_FIELD((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28), u16 *, 0xE) = (u16) M2C_FIELD((((s16) (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m1C) * 0x28) + 0x080CBDD0), u16 *, 6);
    temp_r1_2 = (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m28);
    (((Rec_sub_08024B48_temp_r1_2 *) temp_r1_2)->m10) = temp_r0;
    (((Rec_sub_08024B48_temp_r1_2 *) temp_r1_2)->m14) = 0;
    temp_r2 = (0xC00 & (((Rec_sub_08024B48_temp_r0 *) temp_r0)->m0)) | ((((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m22) << 6) + 0x200) | (((u16) (((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m22) + 8) << 0xC));
    (((Rec_sub_08024B48_temp_r0 *) temp_r0)->m0) = temp_r2;
    (((Rec_sub_08024B48_temp_r0 *) temp_r0)->m0) = (u16) (temp_r2 | *(u16 *)0x020278B2);
    (((Rec_sub_08024B48_temp_r0 *) temp_r0)->m1C) = 0x8000000A;
    (((Rec_sub_08024B48_temp_r0 *) temp_r0)->m14) = (s32) ((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->m8) - ((*(s32 *)(0x02023108 + ((*(u8 *)0x02027898 + 1) << 6)) + 0x8000) & 0xFFFF0000));
    (((Rec_sub_08024B48_temp_r0 *) temp_r0)->m18) = (s32) ((((Rec_sub_08024B48_temp_r0_2 *) temp_r0_2)->mC) - ((*(s32 *)(0x0202310C + ((*(u8 *)0x02027898 + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000));
    temp_r7 = (((Rec_sub_08024B48_arg0 *) arg0)->m5C);
    if (sub_080147D4(temp_r7) < 0) {
        var_r1 = 0xFFFFA800;
        var_r1 -= temp_r7;
    } else {
        var_r1 = temp_r7 + 0x2800;
    }
    sub_0801468C(temp_r0, temp_r7);
    sub_08011368(temp_r0, temp_r1, *(s32 *)(0x080CE8E4 + ((s32) ((var_r1 >> 0xC) << 0x10) >> 0xF)), 1);
    sub_080146D0(temp_r0_2, temp_r7, (((Rec_sub_08024B48_arg0 *) arg0)->m6C));
    (((Rec_sub_08024B48_arg0 *) arg0)->m2) = (u16) (0x1000 | (((Rec_sub_08024B48_arg0 *) arg0)->m2));
    M2C_FIELD((((((Rec_sub_08024B48_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
    sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
}
