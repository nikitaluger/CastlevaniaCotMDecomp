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

M2C_UNK sub_08003740(void *, u16 *);                /* extern */
void *sub_0806D2A0(s32, s32, s32, s32);             /* extern */
M2C_UNK sub_0806D2F8(void *, u16 *);                /* extern */
s32 sub_0806D450(void *, u16 *, void *);            /* extern */
M2C_UNK sub_0806D588(u16 *, void *);                /* extern */
M2C_UNK sub_0806E114(s32, s32, s32);                /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */

void sub_0807ACC8(void *arg0) {
    s32 *var_r7;
    s32 var_r6;
    u16 *temp_r7;
    u16 temp_r1;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r6;

    temp_r6 = M2C_FIELD(arg0, M2C_UNK **, 0x6C);
    temp_r0 = temp_r6 + 4;
    temp_r7 = M2C_FIELD(arg0, u16 **, 0x38);
    if (sub_0806D450(arg0, temp_r7, temp_r0) <= 0) {
        *(s16 *)0x020274D2 = 0x147;
        *(s32 *)0x020274D4 = 0x2D;
        M2C_FIELD(temp_r6, s32 *, 4) = (s32) (M2C_FIELD(temp_r6, s32 *, 4) + M2C_FIELD(temp_r0, s32 *, 8));
        M2C_FIELD(temp_r0, s32 *, 4) = (s32) (M2C_FIELD(temp_r0, s32 *, 4) + M2C_FIELD(temp_r0, s32 *, 0xC));
        temp_r1 = M2C_FIELD(M2C_FIELD(temp_r0, M2C_UNK **, 0x2C), u16 *, 0x14);
        if ((1 & temp_r1) && !(2 & temp_r1)) {
            sub_0806E114(M2C_FIELD(arg0, s32 *, 0x28), 0xB, M2C_FIELD(temp_r6, s32 *, 4));
            var_r7 = (s32 *)0x080E4E14;
            var_r6 = 7;
            __repair_rows: {
                temp_r0_2 = sub_0806D2A0(M2C_FIELD(arg0, s32 *, 0x28), 0x50, 0xA, 0x12);
                if (temp_r0_2 != NULL) {
                    M2C_FIELD(temp_r0_2, s32 *, 0x7C) = (s32) M2C_FIELD(temp_r6, s32 *, 4);
                    M2C_FIELD(temp_r0_2, s32 *, 0x8C) = (s32) M2C_FIELD(temp_r0, s32 *, 4);
                    M2C_FIELD((temp_r0_2 + 0x8C), s32 *, 0x10) = (s32) *var_r7;
                }
                var_r7 += 4;
                var_r6 -= 1;
            }
if (var_r6 >= 0) goto __repair_rows;
            goto block_11;
        }
        *temp_r7 = *(u16 *)0x020278B2;
        sub_08003740(temp_r0 + 0x1C, temp_r7);
        sub_0806D588(temp_r7, temp_r0);
        if ((*(u8 *)0x0202772A == 0x1C) || ((*(u8 *)0x020274DD == 0) && (M2C_FIELD((void *)0x02025FF0, s32 *, 0x10) != 0))) {
            goto block_11;
        }
        sub_0806D2F8(arg0, temp_r7);
        return;
    }
block_11:
    sub_080C31E0(arg0, M2C_FIELD(arg0, s32 *, 0x24));
}
