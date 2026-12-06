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

M2C_UNK sub_08011368(void *, s32, s32, s32);        /* extern */
s32 sub_08014900(s32);                              /* extern */
s32 sub_0801491C(s32);                              /* extern */
s32 sub_08014938(s32);                              /* extern */
M2C_UNK sub_080C31E8(void *, void *, s32, s32);     /* extern */

typedef struct {
    char pad0[0x22];
    s16 m22;
    char pad24[0x14];
    void *m38;
    void *m3C;
} Rec_sub_0802A540_arg0;
typedef struct {
    char pad0[0x2];
    u16 m2;
    char pad4[0x4];
    s32 m8;
    s32 mC;
    s32 m10;
    char pad14[0x34];
    s16 m48;
} Rec_sub_0802A540_temp_r4;
typedef struct {
    char pad0[0x2];
    s16 m2;
} Rec_sub_0802A540_temp_r6;
typedef struct {
    char pad0[0x2];
    u16 m2;
} Rec_sub_0802A540_temp_r7;

void sub_0802A540(void *arg0) {
    s32 temp_r0;
    void *temp_r4;
    void *temp_r6;
    void *temp_r7;

    temp_r7 = (((Rec_sub_0802A540_arg0 *) arg0)->m38);
    temp_r4 = (((Rec_sub_0802A540_arg0 *) arg0)->m3C);
    temp_r0 = temp_r4 + 0x34;
    temp_r6 = temp_r4 + 0x48;
    if (1 & (((Rec_sub_0802A540_temp_r4 *) temp_r4)->m2)) {
        (((Rec_sub_0802A540_temp_r4 *) temp_r4)->m10) = 0;
        M2C_FIELD((((((Rec_sub_0802A540_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 3, *(s32 *)0x08671BD0);
        return;
    }
    if (((((Rec_sub_0802A540_temp_r6 *) temp_r6)->m2) == 0) && (sub_08014900((((Rec_sub_0802A540_temp_r4 *) temp_r4)->m8)) <= 0xE0000) && (sub_0801491C((((Rec_sub_0802A540_temp_r4 *) temp_r4)->mC)) <= 0x120000)) {
        if (0x10 & (((Rec_sub_0802A540_temp_r7 *) temp_r7)->m2)) {
            if (sub_08014938((((Rec_sub_0802A540_temp_r4 *) temp_r4)->m8)) > 0) {
                (((Rec_sub_0802A540_temp_r6 *) temp_r6)->m2) = 1;
            }
        } else if (sub_08014938((((Rec_sub_0802A540_temp_r4 *) temp_r4)->m8)) < 0) {
            (((Rec_sub_0802A540_temp_r6 *) temp_r6)->m2) = 1;
        }
    }
    if ((((Rec_sub_0802A540_temp_r6 *) temp_r6)->m2) == 1) {
        sub_08011368(temp_r7, temp_r0, 0, 0);
        (((Rec_sub_0802A540_temp_r4 *) temp_r4)->m48) = 0xF0;
        (((Rec_sub_0802A540_temp_r4 *) temp_r4)->m10) = 0;
        M2C_FIELD((((((Rec_sub_0802A540_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 2, *(s32 *)0x08671BD0);
        return;
    }
    sub_08011368(temp_r7, temp_r0, 0, 1);
}
