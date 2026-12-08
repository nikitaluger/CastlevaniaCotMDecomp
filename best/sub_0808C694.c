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

M2C_UNK sub_0806D588(void *);                       /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */
extern M2C_UNK sub_0808C9BC;

void sub_0808C694(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    void *temp_r0_3;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r3;
    void *temp_r5;
    void *temp_r5_2;

    temp_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x6C);
    temp_r1 = temp_r3 + 4;
    temp_r5 = M2C_FIELD(arg0, M2C_UNK **, 0x38);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x7C);
    M2C_FIELD(temp_r1, s32 *, 0x30) = temp_r0;
    temp_r0_2 = temp_r0 * 0x10;
    temp_r0_3 = temp_r0_2 + 0x080F3DFC;
    M2C_FIELD(temp_r1, M2C_UNK **, 0x18) = (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0x24);
    M2C_FIELD(arg0, M2C_UNK **, 0x24) = (M2C_UNK *)0x0808C9BD;
    M2C_FIELD(temp_r5, s32 *, 0x24) = (s32) M2C_FIELD(temp_r0_3, s32 *, 8);
    M2C_FIELD(temp_r3, s32 *, 4) = (s32) *(s32 *)(0x080F3DFC + temp_r0_2);
    M2C_FIELD(temp_r1, s32 *, 4) = (s32) M2C_FIELD(temp_r0_3, s32 *, 4);
    sub_0806D588(temp_r5);
    M2C_FIELD(temp_r5, s16 *, 4) = 0x100;
    M2C_FIELD(temp_r5, s16 *, 6) = 0x800;
    M2C_FIELD(temp_r5, s16 *, 8) = 0;
    M2C_FIELD(((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0), s8 *, 0x19) = 0;
    temp_r5_2 = arg0 + 0x18;
    sub_080C31E4(temp_r5_2, arg0 + 0x22, *(s32 *)0x08671BB0);
    temp_r1_2 = (M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0;
    M2C_FIELD(temp_r1_2, u8 *, 0x19) = (u8) (M2C_FIELD(temp_r1_2, u8 *, 0x19) + 1);
    sub_080C31E0(arg0, *(s32 *)((*(u8 *)(temp_r5_2 + (M2C_FIELD(arg0, s16 *, 0x22) * 2)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
}
