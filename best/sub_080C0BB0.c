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

M2C_UNK sub_080C0020(void *, u8 *);                 /* extern */

typedef struct {
    char pad0[0x8];
    u8 m8;
    char pad9[0x1B];
    u16 m24;
    u16 m26;
    u16 m28;
    char pad2A[0x2];
    void *m2C;
} Rec_sub_080C0BB0_arg0;
typedef struct {
    u8 m0;
    char pad1[0x12];
    s8 m13;
} Rec_sub_080C0BB0_var_r4_2;

void sub_080C0BB0(void *arg0) {
    u16 temp_r0;
    u16 temp_r0_2;
    u16 temp_r2;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 temp_r1;
    u8 var_r5;
    u8 var_r5_2;

    temp_r2 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m24);
    if ((temp_r2 != 0) && (temp_r0 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m26) - 1, (((Rec_sub_080C0BB0_arg0 *) arg0)->m26) = temp_r0, ((temp_r0 << 0x10) == 0))) {
        temp_r0_2 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m28) - 0x10;
        (((Rec_sub_080C0BB0_arg0 *) arg0)->m28) = temp_r0_2;
        if ((s32) (temp_r0_2 << 0x10) <= 0) {
            var_r5 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m8);
            var_r4 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m2C);
            if ((s32) var_r5 > 0) {
                do {
                    sub_080C0020(arg0, var_r4);
                    *var_r4 = 0;
                    var_r5 -= 1;
                    var_r4 += 0x50;
                } while ((s32) var_r5 > 0);
            }
        } else {
            (((Rec_sub_080C0BB0_arg0 *) arg0)->m26) = temp_r2;
            var_r5_2 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m8);
            var_r4_2 = (((Rec_sub_080C0BB0_arg0 *) arg0)->m2C);
            if ((s32) var_r5_2 > 0) {
                do {
                    temp_r1 = (((Rec_sub_080C0BB0_var_r4_2 *) var_r4_2)->m0);
                    if (0x80 & temp_r1) {
                        (((Rec_sub_080C0BB0_var_r4_2 *) var_r4_2)->m13) = (s8) ((u16) (((Rec_sub_080C0BB0_arg0 *) arg0)->m28) >> 2);
                        (((Rec_sub_080C0BB0_var_r4_2 *) var_r4_2)->m0) = temp_r1 | 3;
                    }
                    var_r5_2 -= 1;
                    var_r4_2 += 0x50;
                } while ((s32) var_r5_2 > 0);
            }
        }
    }
}
