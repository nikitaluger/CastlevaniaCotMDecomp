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

M2C_UNK sub_08007E24(s32);                          /* extern */
M2C_UNK sub_08013AC4(void *);                       /* extern */
s32 sub_08013B5C(u16 *, void *);                    /* extern */
M2C_UNK sub_08013C8C(void *, u16 *);                /* extern */
M2C_UNK sub_080142C0(void *, void *);               /* extern */
M2C_UNK sub_08097F88(s32, u16 *, void *, void *);   /* extern */
M2C_UNK sub_08098338(s32, u16 *);                   /* extern */
M2C_UNK sub_08098748(s32);                          /* extern */
M2C_UNK sub_08098764(u16 *, void *, s32);           /* extern */
M2C_UNK sub_080BB828(s32, void *, void **);         /* extern */
M2C_UNK sub_080BE550(s32, s32, void *);             /* extern */
M2C_UNK sub_080BE8B8(s32);                          /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_080B9C28(void *arg0) {
    s32 temp_r10;
    u16 *temp_r0;
    u32 var_r4;
    u32 var_r4_2;
    void **temp_r1;
    void **var_r2;
    void **var_r7;
    void *temp_r0_2;
    void *temp_r1_2;
    void *temp_r1_3;
    void *temp_r1_4;
    void *temp_r6;
    void *temp_r6_2;

    temp_r0 = M2C_FIELD(arg0, u16 **, 0x38);
    temp_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    temp_r1 = temp_r6 + 0x48;
    temp_r10 = M2C_FIELD(arg0, s32 *, 0x4C);
    *temp_r0 = (0xFFF & *temp_r0) | ((M2C_FIELD(temp_r6, u16 *, 0x22) + 8) << 0xC);
    sub_08097F88(3, temp_r0, temp_r6, M2C_FIELD(temp_r6, M2C_UNK **, 0x28));
    if ((M2C_FIELD(temp_r1, s32 *, 0x3C) != 1) && ((u32) M2C_FIELD(temp_r6, u32 *, 0x18) <= (u32) M2C_FIELD(temp_r1, u32 *, 0x38))) {
        M2C_FIELD(temp_r1, s32 *, 0x3C) = 1;
        sub_080BE550(M2C_FIELD(temp_r1, s32 *, 0x20), 0, temp_r6);
        sub_08098748(temp_r10);
        sub_080BE8B8(M2C_FIELD(temp_r1, s32 *, 0x34));
    }
    sub_080142C0(arg0, M2C_FIELD(temp_r6, M2C_UNK **, 0x28));
    var_r4 = 0;
    var_r7 = temp_r1;
    do {
        temp_r1_2 = *var_r7;
        var_r7 += 4;
        sub_080142C0(arg0, temp_r1_2);
        var_r4 += 1;
    } while (var_r4 <= 4U);
    if (1 & M2C_FIELD(temp_r6, u16 *, 0)) {
        sub_08013AC4(arg0);
        sub_08007E24(0xBC);
        M2C_FIELD(M2C_FIELD(temp_r6, M2C_UNK **, 0x28), s8 *, 1) = 0;
        var_r4_2 = 0;
        temp_r6_2 = arg0 + 0x18;
        var_r2 = temp_r1;
        do {
            temp_r0_2 = *var_r2;
            var_r2 += 4;
            M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
            var_r4_2 += 1;
        } while (var_r4_2 <= 4U);
        M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
        sub_080C31E4(temp_r6_2, arg0 + 0x22, *(s32 *)0x08671BB0);
        temp_r1_3 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
        M2C_FIELD(temp_r1_3, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_3, u8 *, 0x19) + 1);
        sub_080C31E0(arg0, *(u8 *)((*(u8 *)(temp_r6_2 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
        return;
    }
    if (sub_08013B5C(temp_r0, temp_r6) == 0) {
        M2C_FIELD(arg0, s32 *, 0x14) = 0x086705B8;
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x22) + 1);
        temp_r1_4 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
        M2C_FIELD(temp_r1_4, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_4, u8 *, 0x19) + 1);
        sub_080C31E0(arg0, *(u8 *)((*(u8 *)(arg0 + 0x18 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x22) - 1);
    }
    sub_08098764(temp_r0, temp_r6, temp_r10);
    sub_080BB828(temp_r10, temp_r6, temp_r1);
    sub_08098338(0x19, temp_r0);
    sub_08013C8C(arg0, temp_r0);
}
