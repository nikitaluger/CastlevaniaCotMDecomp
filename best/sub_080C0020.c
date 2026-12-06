/* Partial candidate from function #12884904830 in project #3; rechecked locally. */
/* machine draft (m2c) for agbcc -mthumb-interwork -O2, tried by autopilot */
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

M2C_UNK D_080C0010(s32);                          /* extern */

typedef struct {
    u8 m0;
    char pad1[0x1F];
    void *m20;
} Rec_sub_080D8F4C_arg1;
typedef struct {
    u8 m0;
    u8 m1;
    char pad2[0x2A];
    s32 m2C;
    char pad30[0x4];
    void *m34;
} Rec_sub_080D8F4C_var_r4;

void sub_080C0020(void *arg1) {
    s32 temp_r0;
    void *var_r4;

    if (0x80 & (((Rec_sub_080D8F4C_arg1 *) arg1)->m0)) {
        var_r4 = (((Rec_sub_080D8F4C_arg1 *) arg1)->m20);
        if (var_r4 != NULL) {
            do {
                if ((((Rec_sub_080D8F4C_var_r4 *) var_r4)->m0) != 0) {
                    temp_r0 = (((Rec_sub_080D8F4C_var_r4 *) var_r4)->m1) & 7;
                    if (temp_r0 != 0) {
                        D_080C0010(temp_r0);
                    }
                    (((Rec_sub_080D8F4C_var_r4 *) var_r4)->m0) = 0U;
                }
                (((Rec_sub_080D8F4C_var_r4 *) var_r4)->m2C) = 0;
                var_r4 = (((Rec_sub_080D8F4C_var_r4 *) var_r4)->m34);
            } while (var_r4 != NULL);
        }
        (((Rec_sub_080D8F4C_arg1 *) arg1)->m20) = var_r4;
    }
}
