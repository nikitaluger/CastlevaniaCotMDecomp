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

s32 sub_08002EA8(void) {
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;

    if (((u16) *(s32 *)0x020223E8 != 0) && (*(s32 *)0x020223E8 & 0xFFFF0000)) {
        M2C_FIELD((void *)0x040000D4, s32 *, 0) = 0x020223EC;
        M2C_FIELD((void *)0x040000D4, s32 *, 4) = 0x05000000;
        var_r0_2 = 0x80000200;
        goto block_8;
    }
    if ((u16) *(s32 *)0x020223E8 != 0) {
        M2C_FIELD((void *)0x040000D4, s32 *, 0) = 0x020223EC;
        var_r0_3 = 0x05000000;
        goto block_7;
    }
    var_r0 = 0xFFFF0000;
    if (*(s32 *)0x020223E8 & 0xFFFF0000) {
        M2C_FIELD((void *)0x040000D4, s32 *, 0) = 0x020225EC;
        var_r0_3 = 0x05000200;
block_7:
        M2C_FIELD((void *)0x040000D4, s32 *, 4) = var_r0_3;
        var_r0_2 = 0x80000100;
block_8:
        M2C_FIELD((void *)0x040000D4, s32 *, 8) = var_r0_2;
        var_r0 = M2C_FIELD((void *)0x040000D4, s32 *, 8);
    }
    return var_r0;
}
