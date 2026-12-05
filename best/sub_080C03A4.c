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

M2C_UNK sub_080C0614(s32);                          /* extern */
M2C_UNK sub_080C076C(s32);                          /* extern */
M2C_UNK sub_080C08D0(s32);                          /* extern */
M2C_UNK sub_080C0A44(void *, s32, u8);              /* extern */
M2C_UNK sub_080C2F1C(s32, s32, s32);                /* extern */
extern M2C_UNK sub_080BF7C8;

void sub_080C03A4(void) {
    u32 temp_r0;
    u32 var_r6;
    void *temp_r4;
    void *var_r5;
    void *var_r7;

    sub_080C2F1C((s32) &sub_080BF7C8 & ~1, 0x030041D0, 0x04000100);
    sub_080C076C(0x03003090);
    sub_080C0614(0x030040D0);
    sub_080C08D0(0x83FC00);
    temp_r0 = 0x90000U >> 0x10;
    if (temp_r0 != 0) {
        var_r5 = (void *)0x08106DCC;
        var_r7 = NULL;
        var_r6 = temp_r0;
        do {
            temp_r4 = M2C_FIELD(var_r5, M2C_UNK **, 0);
            sub_080C0A44(temp_r4, *(s32 *)(0x08106DD0 + (s32) var_r7), M2C_FIELD(var_r5, u8 *, 8));
            M2C_FIELD(temp_r4, s32 *, 0x18) = 0x03003000;
            var_r5 += 0xC;
            var_r7 += 0xC;
            var_r6 -= 1;
        } while (var_r6 != 0);
    }
}
