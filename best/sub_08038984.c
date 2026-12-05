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

M2C_UNK sub_08005E80(s32);                          /* extern */
M2C_UNK sub_08011368(void *, s32, s32, s32);        /* extern */
s32 sub_080148AC(void *, s32);                      /* extern */
void *sub_0805FAEC(s32, s32);                       /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_08038984(void *arg0) {
    s32 sp0[16];
    s32 spC;
    s32 sp10;
    void *sp14;
    s32 temp_r4;
    s8 temp_r7;
    s8 var_r4;
    u16 temp_r1_3;
    u8 temp_r1_2;
    void **temp_r5;
    void *temp_r0;
    void *temp_r1;
    void *temp_r1_4;
    void *temp_r9;
    void *var_r10;

    temp_r9 = M2C_FIELD(arg0, M2C_UNK **, 0x38);
    temp_r1 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    spC = temp_r1 + 0x34;
    sub_08005E80(0x189);
    temp_r1_2 = M2C_FIELD(arg0, u8 *, 0xA0);
    if (temp_r1_2 != 0) {
        sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
        return;
    }
    M2C_FIELD(M2C_FIELD(temp_r1, M2C_UNK **, 0x28), u8 *, 1) = temp_r1_2;
    sp10 = 0x15;
    temp_r1_3 = M2C_FIELD(temp_r1, u16 *, 2);
    if (8 & temp_r1_3) {
        sp10 = 0x1A;
        M2C_FIELD(temp_r9, u16 *, 2) = (u16) (0x20 | M2C_FIELD(temp_r9, u16 *, 2));
        M2C_FIELD(temp_r1, s32 *, 0xC) = (s32) (M2C_FIELD(temp_r1, s32 *, 0xC) + 0xFFF20000);
        var_r10 = arg0 + 0x18;
        sp14 = arg0 + 0x22;
    } else if (1 & temp_r1_3) {
        sp10 = 0x1F;
        var_r10 = arg0 + 0x18;
        sp14 = arg0 + 0x22;
        if ((s32) M2C_FIELD(temp_r1, s32 *, 0x10) > 0) {
            M2C_FIELD(temp_r9, u16 *, 2) = (u16) (0x10 | M2C_FIELD(temp_r9, u16 *, 2));
        }
    } else {
        var_r10 = arg0 + 0x18;
        sp14 = arg0 + 0x22;
        if (4 & temp_r1_3) {
            sp10 = 0x1A;
            if (M2C_FIELD(arg0, u8 *, 0xA0) == 0) {
                var_r4 = 0;
                do {
                    temp_r0 = sub_0805FAEC(*(s32 *)0x02027860, 0xEE);
                    temp_r5 = &(&sp0[0])[var_r4];
                    *temp_r5 = temp_r0;
                    temp_r7 = var_r4 + 1;
                    if (temp_r0 != NULL) {
                        M2C_FIELD(temp_r0, u8 *, 0x4C) = (u8) M2C_FIELD(arg0, u8 *, 0x4C);
                        M2C_FIELD(*temp_r5, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r1, s32 *, 8);
                        M2C_FIELD(*temp_r5, s32 *, 0x6C) = (s32) (M2C_FIELD(temp_r1, s32 *, 0xC) + 0xFFFC0000);
                        temp_r4 = (var_r4 + 3) * 8;
                        M2C_FIELD(*temp_r5, s32 *, 0x7C) = sub_080148AC(temp_r9, *(s32 *)(0x080CF07C + temp_r4));
                        M2C_FIELD(*temp_r5, s32 *, 0x8C) = (s32) *(s32 *)(0x080CF080 + temp_r4);
                        M2C_FIELD(*temp_r5, s8 *, 0xA0) = temp_r7;
                    }
                    var_r4 = temp_r7;
                } while ((u32) var_r4 <= 2U);
            }
        }
    }
    sub_08011368(temp_r9, spC, sp10, 0);
    M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
    sub_080C31E4(var_r10, sp14, *(s32 *)0x08671BB0);
    temp_r1_4 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
    M2C_FIELD(temp_r1_4, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_4, u8 *, 0x19) + 1);
    sub_080C31E0(arg0, *(u8 *)((*(u8 *)((M2C_FIELD(arg0, s16 *, 0x22) * 2) + var_r10) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
}
