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

typedef struct {
    char pad0[0x28];
    void *m28;
    char pad2C[0xC];
    void *m38;
    char pad3C[0x4];
    u8 m40;
    char pad41[0x3];
    s8 m44;
} Rec_sub_0800C168_arg0;
typedef struct {
    char pad0[0x14];
    s32 m14;
    s32 m18;
    char pad1C[0x8];
    s32 m24;
    char pad28[0x2];
    u8 m2A;
} Rec_sub_0800C168_temp_r0;

void sub_0800C168(void *arg0) {
    void *temp_r0;

    temp_r0 = (((Rec_sub_0800C168_arg0 *) arg0)->m38);
    if (((s8) M2C_FIELD((((Rec_sub_0800C168_arg0 *) arg0)->m28), u8 *, 0x4C) != 0) || ((s8) (((Rec_sub_0800C168_arg0 *) arg0)->m40) == 0)) {
        (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m2A) = (u8) (0xBF & (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m2A));
    } else {
        (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m2A) = (u8) (0x40 | (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m2A));
        M2C_FIELD((void *)0x03000830, s16 *, 4) = 0x3F50;
        M2C_FIELD((void *)0x03000830, s16 *, 6) = 0x808;
    }
    (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m24) = 0x0863E7DC;
    (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m14) = (s32) *(s32 *)(0x080CAB68 + ((((Rec_sub_0800C168_arg0 *) arg0)->m44) * 8));
    (((Rec_sub_0800C168_temp_r0 *) temp_r0)->m18) = (s32) *(s32 *)(0x080CAB6C + ((((Rec_sub_0800C168_arg0 *) arg0)->m44) * 8));
}
