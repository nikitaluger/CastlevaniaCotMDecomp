/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce */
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

M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_080ADA18(void *arg0) {
    u32 var_r1;
    s32 *var_r3;
    void *temp_r0;
    void *temp_r1;
    void *temp_r2;
    void *temp_r7;
    void *temp_r6;
    u32 *lit;
    u32 new_var;
    u32 new_var2;
    u8 one;
    u32 idx;
    u32 table;

    temp_r2 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    var_r3 = (s32 *)((u8 *)temp_r2 + 0x48);
    if (M2C_FIELD(arg0, u8 *, 0x7C) != 0) {
        do {
            var_r1 = 0;
            lit = (u32 *)0x08671BB0;
            temp_r7 = (u8 *)arg0 + 0x18;
            temp_r6 = (u8 *)arg0 + 0x22;
            one = 1;
            do {
                temp_r0 = *var_r3;
                var_r3++;
                M2C_FIELD(temp_r0, s8 *, 0x90) = one;
                var_r1++;
            } while (var_r1 <= 6U);
            M2C_FIELD(temp_r2, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x4C);
            M2C_FIELD(temp_r2, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
            M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
            sub_080C31E4(temp_r7, temp_r6, *lit);
            temp_r1 = (void *)((u32)(M2C_FIELD(arg0, s16 *, 0x22) * 2) + (u32)arg0);
            M2C_FIELD(temp_r1, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1, u8 *, 0x19) + 1);
            new_var = 2;
            new_var2 = (u32)(M2C_FIELD(arg0, s16 *, 0x22) * 2);
            idx = *(u8 *)((u32)temp_r7 + new_var2);
            table = (u32)M2C_FIELD(arg0, s32 *, 0x14);
            sub_080C31E0(arg0, *(s32 *)((u32)(idx << new_var) + table));
        } while (0);
    }
}
