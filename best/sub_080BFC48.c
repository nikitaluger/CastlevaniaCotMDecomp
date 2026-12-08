/* Partial candidate from function #12884904813 in project #3; rechecked locally. */
/* machine draft (m2c) for agbcc -mthumb-interwork -O2, tried by autopilot */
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

M2C_UNK _080D8B26();                                /* extern */
M2C_UNK ld_r3_tp_adr_i();                             /* extern */

void sub_080BFC48(void *arg1) {
    s32 unset_r12;
    s32 unset_r3;
    s32 unset_r2;
    u8 *temp_r2;
    void *temp_r1;

    temp_r2 = M2C_FIELD(arg1, u8 **, 0x40);
    if (*temp_r2 == 0) {
        M2C_FIELD(arg1, u8 **, 0x40) = (u8 *) (temp_r2 + 1);
        _080D8B26();
        return;
    }
    M2C_FIELD(arg1, u8 *, 3) = (u8) (M2C_FIELD(arg1, u8 *, 3) + 1);
    temp_r1 = SECOND_REG(ld_r3_tp_adr_i());
    if ((u32) unset_r12 < (u32) unset_r3) {
        _080D8B26();
        return;
    }
    M2C_FIELD(temp_r1, s8 *, 3) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x40) = (s32) (unset_r2 + 5);
}
