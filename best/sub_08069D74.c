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

u16 sub_08065CC8(void *, s32, s32, s32);            /* extern */
s32 sub_0806C4B4();                          /* extern */
s32 sub_0806C5EC(void *, s32, s32, s32);        /* extern */
s32 sub_0806C6B0(void *, s32, s32, s32);        /* extern */
s32 sub_080C31E8(void *, void *, u16, s32);     /* extern */

void sub_08069D74(void *arg0_in) {
  void * arg0;
    s32 temp_r0;
    s32 temp_r9;
    s32 temp_r0_2;
    void *temp_r5;

    temp_r5 = (*(s32 **)((s8 *)arg0_in + 0x6C));
    temp_r0 = temp_r5 + 4;
    temp_r9 = (*(s32 *)((s8 *)arg0_in + 0x38));
  arg0 = arg0_in;
  arg0_in = 0;
    temp_r0_2 = sub_0806C4B4(temp_r0);
    if (temp_r0_2 == 0) {
        sub_0806C5EC(arg0, temp_r9, temp_r0, temp_r0);
        if (*(u8 *)0x020274DD == 0xAA) {
            if ((*(u8 *)((s8 *)temp_r5 + 0x12C)) != 0) {
                (*(s8 *)((s8 *)(((*(s16 *)((s8 *)arg0 + 0x22)) * 2) + arg0) + 0x17)) = temp_r0_2;
                sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x29U, *(s32 *)0x08671BD8);
                do { *(s8 *)0x020278B6 = 0; } while (0);
            } else {
                (*(s8 *)((s8 *)(((*(s16 *)((s8 *)arg0 + 0x22)) * 2) + arg0) + 0x17)) = temp_r0_2;
                sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x24U, *(s32 *)0x08671BD8);
                do { *(s8 *)0x020278B6 = 0; } while (0);
            }
        } else {
            (*(s8 *)((s8 *)(((*(s16 *)((s8 *)arg0 + 0x22)) * 2) + arg0) + 0x17)) = temp_r0_2;
            sub_080C31E8(arg0 + 0x18, arg0 + 0x22, sub_08065CC8(arg0, temp_r9, temp_r0, temp_r0), *(s32 *)0x08671BD8);
            do { *(s8 *)0x020278B6 = 0; } while (0);
        }
        *(s8 *)0x020278B5 = 0;
        sub_0806C6B0(arg0, temp_r9, temp_r0, temp_r0);
    }
}
