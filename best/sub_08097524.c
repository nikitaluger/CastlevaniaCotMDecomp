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

M2C_UNK sub_08011344(s32, s32, s16, s32);           /* extern */
s16 sub_080979EC(void *);                           /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E8(void *, void *, s32, s32);     /* extern */

void sub_08097524(void *arg0) {
    s16 temp_r0;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_r0;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r6;

    temp_r8 = M2C_FIELD(arg0, s32 *, 0x38);
    temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0xAC);
    temp_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    temp_r7 = temp_r6 + 0x1C;
    temp_r0 = sub_080979EC(arg0);
    if (temp_r0 == 1) {
        sub_08011344(temp_r8, temp_r7, *(s32 *)(0x08100B98 + (M2C_FIELD(temp_r6, s32 *, 0) * 4)), 0);
        M2C_FIELD(M2C_FIELD(temp_r6, M2C_UNK **, 4), s8 *, 1) = 0;
        M2C_FIELD(temp_r6, s16 *, 0x14) = temp_r0;
        goto block_4;
    }
    if (1 & M2C_FIELD(M2C_FIELD(temp_r4, M2C_UNK **, 4), u16 *, 6)) {
        sub_08011344(temp_r8, temp_r7, *(s32 *)(0x08100B98 + (M2C_FIELD(temp_r6, s32 *, 0) * 4)), 0);
        M2C_FIELD(M2C_FIELD(temp_r6, M2C_UNK **, 4), s8 *, 1) = 0;
        M2C_FIELD(temp_r6, s16 *, 0x14) = 1;
        M2C_FIELD(temp_r6, s16 *, 0x18) = 1;
block_4:
        M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
        temp_r4_2 = arg0 + 0x18;
        sub_080C31E8(temp_r4_2, arg0 + 0x22, 3, *(s32 *)0x08671BD0);
        temp_r1 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
        M2C_FIELD(temp_r1, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1, u8 *, 0x19) + 1);
        sub_080C31E0(arg0, *(u8 *)((*(u8 *)(temp_r4_2 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
        return;
    }
    var_r0 = M2C_FIELD(temp_r6, s32 *, 0x10);
    if (var_r0 < 0) {
        var_r0 += 0xFFFF;
    }
    M2C_FIELD(M2C_FIELD(temp_r6, M2C_UNK **, 4), s16 *, 6) = (s16) ((var_r0 >> 0x10) - 0x1F);
    sub_08011344(temp_r8, temp_r7, *(s32 *)(0x08100B9A + (M2C_FIELD(temp_r6, s32 *, 0) * 4)), 0);
    M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
    temp_r4_3 = arg0 + 0x18;
    sub_080C31E8(temp_r4_3, arg0 + 0x22, 1, *(s32 *)0x08671BD0);
    temp_r1_2 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
    M2C_FIELD(temp_r1_2, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_2, u8 *, 0x19) + 1);
    sub_080C31E0(arg0, *(u8 *)((*(u8 *)(temp_r4_3 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
}
