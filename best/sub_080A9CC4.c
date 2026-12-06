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
M2C_UNK sub_08011368(void *, s32, u8, s32);         /* extern */
s16 sub_08013C2C();                                 /* extern */
M2C_UNK sub_08014288(void *, void *, M2C_UNK *);    /* extern */
M2C_UNK sub_08014668(void *);                       /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */
extern M2C_UNK sub_08097DC8;

void sub_080A9CC4(void *arg0) {
    s16 temp_r0_2;
    s16 temp_r1;
    s32 temp_r7;
    void *temp_r0;
    void *temp_r1_2;
    void *temp_r4;
    void *temp_r4_2;

    temp_r0 = sub_0800355C();
    if ((temp_r0 == NULL) || (M2C_FIELD(arg0, M2C_UNK **, 0x38) = temp_r0, sub_0800168C(arg0, 0, 0x48, 0), (M2C_FIELD(arg0, M2C_UNK **, 0x3C) == NULL)) || (M2C_FIELD(temp_r0, s32 *, 0x1C) = 0x8000000B, temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x3C), temp_r7 = temp_r4 + 0x34, sub_08014288(arg0, temp_r4, &sub_08097DC8), M2C_FIELD(temp_r4, s16 *, 0x1C) = 0x5F, temp_r0_2 = sub_08013C2C(), M2C_FIELD(temp_r4, s16 *, 0x22) = temp_r0_2, ((s32) (temp_r0_2 << 0x10) < 0))) {
        sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
        return;
    }
    temp_r1 = ((M2C_FIELD(temp_r4, s16 *, 0x22) << 6) + 0x200) & 0xFC0;
    M2C_FIELD(temp_r0, s16 *, 0) = temp_r1;
    M2C_FIELD(temp_r0, s16 *, 0) = (s16) (temp_r1 | *(u16 *)0x020278B2);
    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s8 *, 0x7C);
    sub_08014668(temp_r0);
    sub_0801131C(temp_r0, temp_r7, (M2C_FIELD(temp_r4, s16 *, 0x1C) * 0xC) + 0x080CD400);
    sub_08011368(temp_r0, temp_r7, *(s32 *)(0x08102128 + M2C_FIELD(arg0, u8 *, 0x80)), 0);
    M2C_FIELD(arg0, u16 *, 2) = (u16) (M2C_FIELD(arg0, u16 *, 2) | 0x1000);
    M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
    temp_r4_2 = arg0 + 0x18;
    sub_080C31E4(temp_r4_2, arg0 + 0x22, *(s32 *)0x08671BB0);
    temp_r1_2 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
    M2C_FIELD(temp_r1_2, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_2, u8 *, 0x19) + 1);
    sub_080C31E0(arg0, *(u8 *)((*(u8 *)(temp_r4_2 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
}
