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

M2C_UNK sub_080113A8(void *, s32);                  /* extern */
M2C_UNK sub_0801165C(void *, s32);                  /* extern */
M2C_UNK sub_080146D0(void *, s32, s32);             /* extern */
s32 sub_080C2F20(s32, s32);                         /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

typedef struct {
    char pad0[0x22];
    s16 m22;
    char pad24[0x14];
    void *m38;
    void *m3C;
} Rec_sub_08037488_arg0;
typedef struct {
    u16 m0;
    char pad2[0x2];
    s16 m4;
    s16 m6;
} Rec_sub_08037488_temp_r6;
typedef struct {
    char pad0[0x22];
    u16 m22;
    char pad24[0x4];
    void *m28;
    char pad2C[0x1C];
    s32 m48;
} Rec_sub_08037488_temp_r0;

void sub_08037488(void *arg0) {
    s32 temp_r1;
    s32 var_r0;
    s32 var_r1;
    void *temp_r0;
    void *temp_r6;

    do { temp_r6 = (((Rec_sub_08037488_arg0 *) arg0)->m38); } while (0);
    temp_r0 = (((Rec_sub_08037488_arg0 *) arg0)->m3C);
    var_r0 = (((Rec_sub_08037488_temp_r0 *) temp_r0)->m48);
    if (1 & M2C_FIELD((((((Rec_sub_08037488_arg0 *) arg0)->m22) * 2) + arg0), u8 *, 0x19)) {
        do { do { var_r1 = 0xFFF & (((Rec_sub_08037488_temp_r6 *) temp_r6)->m0); } while (0); } while (0);
        var_r0 = 0xC000;
    } else {
        do { do { var_r1 = 0xFFF & (((Rec_sub_08037488_temp_r6 *) temp_r6)->m0); } while (0); } while (0);
        var_r0 = ((((Rec_sub_08037488_temp_r0 *) temp_r0)->m22) + 8) << 0xC;
    }
    (((Rec_sub_08037488_temp_r6 *) temp_r6)->m0) = (u16) (var_r1 | var_r0);
    sub_080113A8(temp_r6, temp_r0 + 0x34);
    sub_080146D0(temp_r0, M2C_FIELD((temp_r0 + 0x48), s32 *, 4), (((Rec_sub_08037488_temp_r0 *) temp_r0)->m48));
    sub_0801165C(temp_r0, 0); temp_r1 = var_r0 + 0xFFFFD000;
    (((Rec_sub_08037488_temp_r0 *) temp_r0)->m48) = temp_r1;
    (((Rec_sub_08037488_temp_r6 *) temp_r6)->m4) = (s16) (0x100 - sub_080C2F20(temp_r1 * 0xFF, 0x40000));
    (((Rec_sub_08037488_temp_r6 *) temp_r6)->m6) = (s16) (sub_080C2F20((((Rec_sub_08037488_temp_r0 *) temp_r0)->m48) * 0x500, 0x40000) + 0x100);
    if ((s32) (((Rec_sub_08037488_temp_r0 *) temp_r0)->m48) <= 0) {
        do { (((Rec_sub_08037488_temp_r6 *) temp_r6)->m0) = (u16) ((0xFFF & (((Rec_sub_08037488_temp_r6 *) temp_r6)->m0)) | (((((Rec_sub_08037488_temp_r0 *) temp_r0)->m22) + 8) << 0xC));
        (((Rec_sub_08037488_temp_r0 *) temp_r0)->m48) = 0;
        (((Rec_sub_08037488_temp_r6 *) temp_r6)->m4) = 0x100;
        (((Rec_sub_08037488_temp_r6 *) temp_r6)->m6) = 0x100;
        M2C_FIELD((((Rec_sub_08037488_temp_r0 *) temp_r0)->m28), s8 *, 1) = 1; } while (0);
        M2C_FIELD((((((Rec_sub_08037488_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
        sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
    }
}
