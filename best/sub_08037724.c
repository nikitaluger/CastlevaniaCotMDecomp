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

M2C_UNK sub_080C2E68(u16 *, s32, s32);          /* extern */

void sub_08037724(void *arg0, void *arg1) {
    s32 sp0[16];
    u8 sp[256];
    u32 temp_r1_2;
    u8 temp_r1;

    sub_080C2E68((u16 *) &sp0[0], 0x080CEFD4, 0x20);
    temp_r1 = M2C_FIELD(arg1, u8 *, 8) + 1;
    M2C_FIELD(arg1, u8 *, 8) = temp_r1;
    temp_r1_2 = (u32) (temp_r1 << 0x18) >> 0x19;
    M2C_FIELD(arg0, s16 *, 4) = (s16) (*(s32 *)(((temp_r1_2 & 0xF) * 2) + sp) + 0x100);
    M2C_FIELD(arg0, s16 *, 6) = (s16) ((&sp0[0])[(temp_r1_2 + 8) & 0xF] + 0x100);
}
