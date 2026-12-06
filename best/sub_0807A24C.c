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

M2C_UNK sub_08003740(void *);                       /* extern */
M2C_UNK sub_08005E80(s32);                          /* extern */
M2C_UNK sub_080168C4();                             /* extern */
void *sub_080168F8();                               /* extern */
M2C_UNK sub_0806D330(void *, u16 *);                /* extern */
s32 sub_0806D518(void *, u16 *, void *);            /* extern */
M2C_UNK sub_0806D588(u16 *, void *);                /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

typedef struct {
    char pad0[0x22];
    s16 m22;
    s32 m24;
    char pad28[0x10];
    void *m38;
    char pad3C[0x30];
    void *m6C;
} Rec_sub_0807A24C_arg0;
typedef struct {
    char pad0[0x4];
    s32 m4;
    s32 m8;
    s32 mC;
    s32 m10;
    s32 m14;
    char pad18[0x14];
    void *m2C;
    char pad30[0x1C];
    void *m4C;
    u8 m50;
} Rec_sub_0807A24C_temp_r7;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_sub_0807A24C_temp_r6;
typedef struct {
    char pad0[0x1];
    u8 m1;
    char pad2[0x6];
    s32 m8;
} Rec_sub_0807A24C_temp_r0_4;

void sub_0807A24C(void *arg0) {
    s32 temp_r0_2;
    s32 temp_r0_3;
    u16 *temp_r0;
    void *temp_r0_4;
    void *temp_r6;
    void *temp_r7;

    temp_r6 = (((Rec_sub_0807A24C_arg0 *) arg0)->m6C);
    temp_r7 = temp_r6 + 4;
    temp_r0 = (((Rec_sub_0807A24C_arg0 *) arg0)->m38);
    if (sub_0806D518(arg0, temp_r0, temp_r7) == 0) {
        temp_r0_2 = (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->mC) + 0x4000;
        (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->mC) = temp_r0_2;
        if (temp_r0_2 > 0x80000) {
            (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->mC) = 0x80000;
        }
        (((Rec_sub_0807A24C_temp_r6 *) temp_r6)->m4) = (s32) ((((Rec_sub_0807A24C_temp_r6 *) temp_r6)->m4) + (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m8));
        (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m4) = (s32) ((((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m4) + (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->mC));
        temp_r0_3 = (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m14) - 1;
        (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m14) = temp_r0_3;
        if (temp_r0_3 == 0) {
            sub_08005E80(0x14C);
            (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m14) = 0x1E;
        }
        sub_080168C4();
loop_7:
        temp_r0_4 = sub_080168F8();
        if (temp_r0_4 != NULL) {
            if ((((Rec_sub_0807A24C_temp_r0_4 *) temp_r0_4)->m8) != (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m2C)) {
                goto loop_7;
            }
            (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m4C) = temp_r0_4;
            (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m50) = (u8) (((Rec_sub_0807A24C_temp_r0_4 *) temp_r0_4)->m1);
            M2C_FIELD((((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m2C), s16 *, 0x16) = 5;
            (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m10) = 0x12C;
            (((Rec_sub_0807A24C_temp_r7 *) temp_r7)->m14) = 1;
            M2C_FIELD((((((Rec_sub_0807A24C_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
            sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
        }
        *temp_r0 = *(u16 *)0x020278B2;
        sub_08003740(temp_r6 + 0x20);
        sub_0806D588(temp_r0, temp_r7);
        if ((*(u8 *)0x0202772A == 0x1C) || ((*(u8 *)0x020274DD == 0) && (M2C_FIELD((void *)0x02025FF0, s32 *, 0x10) != 0))) {
            sub_080C31E0(arg0, (((Rec_sub_0807A24C_arg0 *) arg0)->m24));
            return;
        }
        sub_0806D330(arg0, temp_r0);
    }
}
