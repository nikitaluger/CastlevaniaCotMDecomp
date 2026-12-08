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
M2C_UNK sub_08007ED0();                             /* extern */
M2C_UNK sub_08007EF8();                             /* extern */
s16 sub_0800BF70(void *);                           /* extern */
M2C_UNK sub_080C31E8(void *, void *, s32, s32);     /* extern */

void sub_0800A9EC(void *arg0) {
    u8 temp_r6;
    void *temp_r4;
    void *var_r2;

    do {
    temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
    M2C_FIELD(M2C_FIELD(temp_r4, M2C_UNK **, 0x630), s8 *, 0x40) = 0;
    temp_r6 = M2C_FIELD(temp_r4, u8 *, 0x639);
    } while (0);
    if (temp_r6 != 0) {
        sub_08005E80(0x15C);
        sub_08007ED0();
        var_r2 = NULL;
        do {
            *(u8 *)(s32 *)((s32)0x02025369 + (s32) var_r2) = (u8) *(u8 *)((s32)temp_r4 + (s32)0x600 + var_r2);
            var_r2 = (void *) (u8) (var_r2 + 1);
        } while ((u32) var_r2 <= 7U);
        *(s16 *)0x020253F4 = sub_0800BF70(temp_r4);
        sub_08007EF8();
        M2C_FIELD((void *)0x02025FF0, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 0x50);
        *(s32 *)0x020278D0 = 5;
        M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x17) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x11, *(s32 *)0x08671BD8);
        return;
    }
    sub_08005E80(0x159);
    M2C_FIELD(temp_r4, s8 *, 0x635) = 1;
    M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), u8 *, 0x17) = temp_r6;
    sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x10, *(s32 *)0x08671BD8);
}
