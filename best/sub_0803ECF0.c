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
s32 sub_08013558(void *, void *, void *);           /* extern */
s32 sub_08013B5C(void *, void *);                   /* extern */
M2C_UNK sub_08013CF4(void *, s32, s32);             /* extern */
M2C_UNK sub_08013EEC(void *);                       /* extern */
s32 sub_080141AC(void *, void *);                   /* extern */
M2C_UNK sub_080142FC(void *, void *);               /* extern */
M2C_UNK sub_0803F24C(void *);                       /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E8(void *, void *, s32, s32);     /* extern */

void sub_0803ECF0(void *arg0) {
    s32 temp_r3;
    u16 *temp_r8;
    u16 temp_r1;
    void *temp_r1_2;
    void *temp_r2;
    void *temp_r2_2;
    void *temp_r6;
    void *temp_r7;

    temp_r7 = M2C_FIELD(arg0, M2C_UNK **, 0x38);
    temp_r8 = M2C_FIELD(arg0, u16 **, 0xAC);
    temp_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    if (sub_080141AC(temp_r7, temp_r6) == 1) {
        return;
    }
    M2C_FIELD(temp_r7, u16 *, 0) = (u16) ((0xFFF & M2C_FIELD(temp_r7, u16 *, 0)) | ((M2C_FIELD(temp_r6, u16 *, 0x22) + 8) << 0xC));
    if (1 & M2C_FIELD(temp_r6, u16 *, 0)) {
        M2C_FIELD(M2C_FIELD(temp_r6, M2C_UNK **, 0x28), u8 *, 1) = 0U;
    } else {
        temp_r2 = M2C_FIELD(temp_r6, M2C_UNK **, 0x28);
        M2C_FIELD(temp_r2, u8 *, 1) = (u8) (5 | M2C_FIELD(temp_r2, u8 *, 1));
    }
    if (sub_08013558(temp_r7, temp_r6, M2C_FIELD(temp_r6, M2C_UNK **, 0x28)) != 0) {
        temp_r1 = M2C_FIELD(temp_r6, u16 *, 0);
        if (0xC & temp_r1) {
            M2C_FIELD(temp_r6, u16 *, 0) = (u16) ((0xFFF3 & temp_r1) | 1);
        }
    }
    sub_080142FC(arg0, M2C_FIELD(temp_r6, M2C_UNK **, 0x28));
    if ((1 & M2C_FIELD(temp_r6, u16 *, 0)) && (M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), u8 *, 0x1A) != 5)) {
        temp_r2_2 = M2C_FIELD(temp_r6, M2C_UNK **, 0x28);
        temp_r3 = (*(u8 *)0x02027898 + 1) << 6;
        sub_08013CF4(temp_r6, (M2C_FIELD(temp_r2_2, s16 *, 0x30) << 0x10) + 0x8000 + *(s32 *)(0x02023108 + temp_r3), (M2C_FIELD(temp_r2_2, s16 *, 0x32) << 0x10) + 0xFFFF8000 + *(s32 *)(0x0202310C + temp_r3));
        sub_08013EEC(temp_r6);
        *temp_r8 |= 4;
        sub_0803F24C(arg0);
        M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x1B) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 5, *(s32 *)0x08671BDC);
    }
    if (sub_08013B5C(temp_r7, temp_r6) == 0) {
        M2C_FIELD(arg0, s32 *, 0x14) = 0x0866E060;
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x22) + 1);
        temp_r1_2 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
        M2C_FIELD(temp_r1_2, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_2, u8 *, 0x19) + 1);
        sub_080C31E0(arg0, *(u8 *)((*(u8 *)(arg0 + 0x18 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x22) - 1);
        if (!(0x8000 & M2C_FIELD(arg0, u16 *, 2))) {
            sub_080113A8(temp_r7, temp_r6 + 0x34);
            sub_0801165C(temp_r6, 0);
            goto block_14;
        }
    } else {
block_14:
        M2C_FIELD(temp_r7, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r6, s32 *, 8) - ((*(s32 *)(0x02023108 + ((*(u8 *)0x02027898 + 1) << 6)) + 0x8000) & 0xFFFF0000));
        M2C_FIELD(temp_r7, s32 *, 0x18) = (s32) ((M2C_FIELD(temp_r6, s32 *, 0xC) + M2C_FIELD((temp_r6 + 0x48), s32 *, 8)) - ((*(s32 *)(0x0202310C + ((*(u8 *)0x02027898 + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000));
    }
}
