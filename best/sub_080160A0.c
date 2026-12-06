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

void sub_080160A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    u16 temp_r1;
    void *temp_r4;

    M2C_FIELD(M2C_FIELD(arg4, M2C_UNK **, 0x1C), u16 *, 0) = (u16) M2C_FIELD(arg4, u16 *, 2);
    temp_r1 = M2C_FIELD(arg4, u16 *, 2);
    if (0xF0 & temp_r1) {
        if (0x60 & temp_r1) {
            temp_r4 = M2C_FIELD(arg4, M2C_UNK **, 0x1C);
            M2C_FIELD(temp_r4, s32 *, 4) = (s32) ((M2C_FIELD(arg4, s32 *, 0xC) - (M2C_FIELD(arg4, s32 *, 4) + M2C_FIELD(arg4, s32 *, 0x14))) + ((arg0 & 0xFFFF0000) - (arg2 & 0xFFFF0000)));
            M2C_FIELD(temp_r4, s32 *, 8) = (s32) ((arg1 & 0xFFFF0000) - (arg3 & 0xFFFF0000));
        } else {
            M2C_FIELD(M2C_FIELD(arg4, M2C_UNK **, 0x1C), s32 *, 4) = (s32) ((arg0 & 0xFFFF0000) - (arg2 & 0xFFFF0000));
            goto block_5;
        }
    } else {
        M2C_FIELD(M2C_FIELD(arg4, M2C_UNK **, 0x1C), s32 *, 4) = (s32) ((M2C_FIELD(arg4, s32 *, 0xC) - (M2C_FIELD(arg4, s32 *, 4) + M2C_FIELD(arg4, s32 *, 0x14))) + ((arg0 & 0xFFFF0000) - (arg2 & 0xFFFF0000)));
block_5:
        M2C_FIELD(M2C_FIELD(arg4, M2C_UNK **, 0x1C), s32 *, 8) = (s32) ((M2C_FIELD(arg4, s32 *, 0x10) - (M2C_FIELD(arg4, s32 *, 8) + M2C_FIELD(arg4, s32 *, 0x18))) + ((arg1 & 0xFFFF0000) - (arg3 & 0xFFFF0000)));
    }
    M2C_FIELD(M2C_FIELD(arg4, M2C_UNK **, 0x1C), s32 *, 0xC) = (s32) (arg0 - arg2);
    M2C_FIELD(M2C_FIELD(arg4, M2C_UNK **, 0x1C), s32 *, 0x10) = (s32) (arg1 - arg3);
}
