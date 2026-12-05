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

M2C_UNK _0806AB04(void *, s32, void *, void *);     /* extern */
u16 _0806BCD8(void *, s32, void *, void *);         /* extern */
M2C_UNK sub_08003740(void *, s32);                  /* extern */
M2C_UNK sub_0806A7AC(s32, void *, s32);             /* extern */
M2C_UNK sub_0806A884(s32, void *);                  /* extern */
s8 sub_0806B104(s32, void *, void *);               /* extern */
M2C_UNK sub_0806B280(void *, s32, void *, void *);  /* extern */
s32 sub_0806B3E8(void *, s32, void *, void *);      /* extern */
s32 sub_0806B820(void *, s32, void *, void *);      /* extern */
s32 sub_0806BA98(void *, s32, void *, void *);      /* extern */
M2C_UNK sub_0806C49C(s32, void *);                  /* extern */
s32 sub_0806C4B4(void *, void *);                   /* extern */
M2C_UNK sub_0806C5EC(void *, s32, void *, void *);  /* extern */
M2C_UNK sub_0806C6B0(void *, s32, void *, void *);  /* extern */
M2C_UNK sub_080850B4(void *, void *);               /* extern */
M2C_UNK sub_080C31E8(void *, void *, s32, s32);     /* extern */

typedef struct {
    char pad0[0x18];
    u8 m18;
    char pad19[0x9];
    s16 m22;
    char pad24[0x14];
    s32 m38;
    char pad3C[0x30];
    void *m6C;
} Rec_sub_080633D8_arg0;
typedef struct {
    char pad0[0xD0];
    u16 mD0;
} Rec_sub_080633D8_temp_r0;
typedef struct {
    char pad0[0x40];
    s32 m40;
    char pad44[0x8];
    s32 m4C;
    char pad50[0x18];
    s32 m68;
    char pad6C[0x58];
    s32 mC4;
    char padC8[0x6];
    u16 mCE;
} Rec_sub_080633D8_temp_r6;

void sub_080633D8(void *arg0) {
    s32 temp_r7;
    s32 temp_r8;
    s8 temp_r0_2;
    u16 temp_r0_3;
    u16 temp_r1;
    void *temp_r0;
    void *temp_r6;

    temp_r0 = (((Rec_sub_080633D8_arg0 *) arg0)->m6C);
    temp_r6 = temp_r0 + 4;
    temp_r8 = (((Rec_sub_080633D8_arg0 *) arg0)->m38);
    if (sub_0806C4B4(temp_r6, temp_r6) != 0) {
        return;
    }
    sub_0806C5EC(arg0, temp_r8, temp_r6, temp_r6);
    sub_080850B4(arg0, temp_r6);
    if ((sub_0806B3E8(arg0, temp_r8, temp_r6, temp_r6) == 0) && (sub_0806B820(arg0, temp_r8, temp_r6, temp_r6) == 0) && (sub_0806BA98(arg0, temp_r8, temp_r6, temp_r6) == 0)) {
        temp_r0_2 = sub_0806B104(temp_r8, temp_r6, temp_r6);
        if (temp_r0_2 == 0) {
            sub_0806C49C(temp_r8, temp_r6);
            M2C_FIELD((((((Rec_sub_080633D8_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = temp_r0_2;
            sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 4, *(s32 *)0x08671BD0);
        } else {
            temp_r1 = (((Rec_sub_080633D8_temp_r0 *) temp_r0)->mD0) | 0xC;
            (((Rec_sub_080633D8_temp_r0 *) temp_r0)->mD0) = temp_r1;
            if (*(u8 *)0x02025733 != 0) {
                (((Rec_sub_080633D8_temp_r0 *) temp_r0)->mD0) = (u16) (temp_r1 | 1);
            }
            if ((((Rec_sub_080633D8_temp_r6 *) temp_r6)->m68) == 0) {
                sub_0806B280(arg0, temp_r8, temp_r6, temp_r6);
                M2C_FIELD((((((Rec_sub_080633D8_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
                sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 7, *(s32 *)0x08671BD0);
            }
        }
    }
    _0806AB04(arg0, temp_r8, temp_r6, temp_r6);
    if ((((Rec_sub_080633D8_arg0 *) arg0)->m18) == 6) {
        if ((0x100 & (((Rec_sub_080633D8_temp_r6 *) temp_r6)->mCE)) && ((((Rec_sub_080633D8_temp_r6 *) temp_r6)->m68) == 1)) {
            (((Rec_sub_080633D8_temp_r6 *) temp_r6)->m68) = 2;
            sub_0806A7AC(temp_r8, temp_r6, 0x1E);
        }
        if (((((Rec_sub_080633D8_arg0 *) arg0)->m18) == 6) && !(0x100 & (((Rec_sub_080633D8_temp_r6 *) temp_r6)->mCE)) && ((((Rec_sub_080633D8_temp_r6 *) temp_r6)->m68) == 2)) {
            (((Rec_sub_080633D8_temp_r6 *) temp_r6)->m68) = 1;
            if (*(u8 *)0x020274DD != 0x35) {
                sub_0806A7AC(temp_r8, temp_r6, 7);
            } else {
                sub_0806A7AC(temp_r8, temp_r6, 0x55);
            }
        }
    }
    if ((((Rec_sub_080633D8_temp_r6 *) temp_r6)->m40) == 0) {
        temp_r7 = (((Rec_sub_080633D8_temp_r6 *) temp_r6)->m4C);
        if (temp_r7 == 0) {
            sub_0806A7AC(temp_r8, temp_r6, 0x10);
            M2C_FIELD((((((Rec_sub_080633D8_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = (s8) temp_r7;
            sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 3, *(s32 *)0x08671BD0);
        }
    }
    sub_0806A884(temp_r8, temp_r6);
    temp_r0_3 = _0806BCD8(arg0, temp_r8, temp_r6, temp_r6);
    (((Rec_sub_080633D8_temp_r6 *) temp_r6)->mC4) = (s32) temp_r0_3;
    if (temp_r0_3 != 0) {
        M2C_FIELD((((((Rec_sub_080633D8_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, (((Rec_sub_080633D8_temp_r6 *) temp_r6)->mC4), *(s32 *)0x08671BD0);
    }
    sub_08003740(temp_r6 + 0x28, temp_r8);
    sub_0806C6B0(arg0, temp_r8, temp_r6, temp_r6);
}
