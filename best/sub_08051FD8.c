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

s32 sub_080C31E8(void *, void *, u16, s32);     /* extern */

void sub_08051FD8(void *arg0, void *arg1) {
    s32 var_r4;
    s8 temp_r0;
    s8 var_r6;
    u32 temp_r1;
    u32 var_r0;
    u32 var_r5;
    void *var_r3;

    temp_r0 = (*(s8 *)((s8 *)arg1 + 6));
    var_r4 = 0;
    if ((s32) temp_r0 > 0) {
        s8 var_r6_arm;
        var_r6_arm = temp_r0;
    } else if ((s32) temp_r0 < 0) {
        s8 temp;
        temp = *(s8 *)((s8 *)arg1 + 6);
        var_r4 = temp; var_r6 = 0 - var_r4;
    } else {
        temp_r0 = (*(s8 *)((s8 *)arg1 + 6));
    }
    var_r3 = arg1 + 0x60;
    var_r5 = 0;
    { do {
        if ((s32) (*(s8 *)((s8 *)arg1 + 6)) > 0) {
            var_r0 = 8 - var_r5;
        } else {
            var_r0 = var_r5;
        }
        temp_r1 = var_r0 * temp_r0;
        if (((u32) ((*(u8 *)((s8 *)arg1 + 4))) >= temp_r1) && ((u32) ((*(u8 *)((s8 *)arg1 + 4))) < (u32) ((temp_r1 + (*(u8 *)((s8 *)arg1 + 5))) - 1))) {
            (*(s32 *)((s8 *)var_r3 + 0)) = (s32) ((*(s32 *)((s8 *)var_r3 + 0)) + *(u8 *)(arg1 + 0x10 + var_r4));
            (*(s32 *)((s8 *)var_r3 + 0x24)) = (s32) ((*(s32 *)((s8 *)var_r3 + 0x24)) + *(u8 *)(arg1 + 0x34 + var_r4));
        } else if (((*(u8 *)((s8 *)arg1 + 4))) == ((temp_r1 + (*(u8 *)((s8 *)arg1 + 5))) - 1)) {
            (*(s32 *)((s8 *)var_r3 + 0)) = (s32) *(u8 *)(arg1 + 0xB0 + var_r4);
            (*(s32 *)((s8 *)var_r3 + 0x24)) = (s32) *(u8 *)(arg1 + 0xD4 + var_r4);
        }
        var_r3 += 4;
        var_r4 += 4;
        var_r5 += 1;
    } while (var_r5 <= 8U); }
    (*(u8 *)((s8 *)arg1 + 4)) = (u8) ((*(u8 *)((s8 *)arg1 + 4)) + 1);
    if ((*(u8 *)((s8 *)arg1 + 4)) == ((temp_r0 * 9) + (*(u8 *)((s8 *)arg1 + 5)))) {
        (*(s8 *)((s8 *)(((*(s16 *)((s8 *)arg0 + 0x22)) * 2) + arg0) + 0x19)) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, (*(u16 *)((s8 *)arg1 + 2)), *(s32 *)0x08671BD0);
    }
}
