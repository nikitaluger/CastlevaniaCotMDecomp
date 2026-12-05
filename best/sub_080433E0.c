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
M2C_UNK sub_08011368(void *, s32, s32, s32);        /* extern */
s16 sub_08013C2C(s16);                              /* extern */
M2C_UNK sub_08014668(void *);                       /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_080433E0(void *arg0) {
    s16 temp_r0_3;
    s32 temp_r0_2;
    u16 temp_r2;
    void *temp_r0;
    void *temp_r5;

    temp_r0 = sub_0800355C();
    if ((temp_r0 == NULL) || (M2C_FIELD(arg0, M2C_UNK **, 0x38) = temp_r0, sub_0800168C(arg0, 0, 0x48, 0), temp_r5 = M2C_FIELD(arg0, M2C_UNK **, 0x3C), (temp_r5 == NULL)) || (temp_r0_2 = temp_r5 + 0x34, M2C_FIELD(temp_r5, u16 *, 0x1C) = (u16) M2C_FIELD(arg0, u16 *, 0x7C), M2C_FIELD(temp_r5, s32 *, 0x18) = 1, M2C_FIELD(temp_r5, s32 *, 8) = (s32) (M2C_FIELD(arg0, s16 *, 0x4C) << 0x10), M2C_FIELD(temp_r5, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s16 *, 0x54) << 0x10), temp_r0_3 = sub_08013C2C((s16) M2C_FIELD(temp_r5, u16 *, 0x1C)), M2C_FIELD(temp_r5, s16 *, 0x22) = temp_r0_3, ((s32) (temp_r0_3 << 0x10) < 0))) {
        sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
        return;
    }
    sub_0801131C(temp_r0, temp_r0_2, ((s16) M2C_FIELD(temp_r5, u16 *, 0x1C) * 0xC) + 0x080CD400);
    temp_r2 = (0xC00 & M2C_FIELD(temp_r0, u16 *, 0)) | (((M2C_FIELD(temp_r5, s16 *, 0x22) << 6) + 0x200) | (((u16) M2C_FIELD(temp_r5, s16 *, 0x22) + 8) << 0xC));
    M2C_FIELD(temp_r0, u16 *, 0) = temp_r2;
    M2C_FIELD(temp_r0, u16 *, 0) = (u16) (temp_r2 | *(u16 *)0x020278B2);
    M2C_FIELD(temp_r0, s32 *, 0x1C) = 0x8000000A;
    M2C_FIELD(temp_r0, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r5, s32 *, 8) - ((*(s32 *)(0x02023108 + ((*(u8 *)0x02027898 + 1) << 6)) + 0x8000) & 0xFFFF0000));
    M2C_FIELD(temp_r0, s32 *, 0x18) = (s32) (M2C_FIELD(temp_r5, s32 *, 0xC) - ((*(s32 *)(0x0202310C + ((*(u8 *)0x02027898 + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000));
    M2C_FIELD(temp_r5, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
    M2C_FIELD(temp_r5, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x6C);
    sub_08014668(temp_r0);
    sub_08011368(temp_r0, temp_r0_2, 0xC, 1);
    M2C_FIELD(arg0, u16 *, 2) = (u16) (M2C_FIELD(arg0, u16 *, 2) | 0x1000);
    M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
    sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
}
