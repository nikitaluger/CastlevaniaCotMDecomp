/* machine draft (m2c) for agbcc -mthumb-interwork -O2 -fno-strength-reduce, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK sub_0800168C(void *, s32, s32, s32);        /* extern */
void *sub_0800355C();                               /* extern */
M2C_UNK sub_0801131C(void *, s32, s32);             /* extern */
s16 sub_08013C2C(s16);                              /* extern */
void *sub_08016190();                               /* extern */
M2C_UNK sub_08022760(void *);                       /* extern */
M2C_UNK sub_0802279C(void *);                       /* extern */
M2C_UNK sub_080227D4(void *, void *);               /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

typedef struct {
    char pad0[0x2];
    u16 m2;
    char pad4[0x1E];
    s16 m22;
    char pad24[0x14];
    void *m38;
    void *m3C;
    char pad40[0xC];
    s16 m4C;
    char pad4E[0x6];
    s16 m54;
    char pad56[0x26];
    u16 m7C;
} Rec_sub_080221F0_arg0;
typedef struct {
    char pad0[0x8];
    s32 m8;
    s32 mC;
    char pad10[0x8];
    s32 m18;
    u16 m1C;
    char pad1E[0x4];
    s16 m22;
    char pad24[0x4];
    void *m28;
    char pad2C[0x1C];
    s16 m48;
} Rec_sub_080221F0_temp_r0_2;
typedef struct {
    char pad0[0x1];
    s8 m1;
} Rec_sub_080221F0_temp_r0_4;
typedef struct {
    char pad0[0x10];
    void *m10;
    s16 m14;
} Rec_sub_080221F0_temp_r0_5;
typedef struct {
    u16 m0;
    char pad2[0x12];
    s32 m14;
    s32 m18;
    s32 m1C;
    char pad20[0x8];
    s16 m28;
} Rec_sub_080221F0_temp_r0;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s32 m4;
} Rec_sub_080221F0_temp_r0_6;
typedef struct {
    char pad0[0x1];
    s8 m1;
} Rec_sub_080221F0_temp_r0_7;
typedef struct {
    char pad0[0x10];
    void *m10;
    s16 m14;
} Rec_sub_080221F0_temp_r0_8;

void sub_080221F0(void *arg0) {
    s16 carry;
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    s16 temp_r0_3;
    
    s32 temp_r2;
    void **temp_r4;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_4;
    void *temp_r0_5;
    void *temp_r0_5_1;
    
    void *temp_r0_7;
    void *temp_r0_8;
    u16 temp;
    void *temp2;

    { temp_r0 = sub_0800355C(); }
    if (temp_r0 == NULL) {
        sub_0802279C(arg0);
        { M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x24)(arg0); return; }
    }
    (((Rec_sub_080221F0_arg0 *) arg0)->m38) = temp_r0;
    sub_0800168C(arg0, 0, 0x84, 0);
    if ((((Rec_sub_080221F0_arg0 *) arg0)->m3C) != NULL) {
        temp_r0_2 = (((Rec_sub_080221F0_arg0 *) arg0)->m3C);
        M2C_FIELD(temp_r0_2, M2C_UNK (**)(void *), 0x24) = (M2C_UNK (*)(void *)) M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x24);
        M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x24) = sub_08022760;
        (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C) = (u16) (((Rec_sub_080221F0_arg0 *) arg0)->m7C);
        (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m18) = 1;
        (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m8) = (s32) ((((Rec_sub_080221F0_arg0 *) arg0)->m4C) << 0x10);
        (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->mC) = (s32) ((((Rec_sub_080221F0_arg0 *) arg0)->m54) << 0x10);
        do
        {
          carry = (s16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C);
          carry = sub_08013C2C(carry);
          temp_r0_3 = carry;
        }
        while (0);
        (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m22) = temp_r0_3;
        if (((s32) (temp_r0_3 << 0x10) < 0) || (sub_0801131C(temp_r0, ((((Rec_sub_080221F0_arg0 *) arg0)->m3C)) + 0x34, ((s16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C) * 0xC) + 0x080CD400), temp_r0_4 = sub_08016190(), (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28) = temp_r0_4, (temp_r0_4 == NULL))) {
            { M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x24)(arg0); return; }
        }
        (((Rec_sub_080221F0_temp_r0_4 *) temp_r0_4)->m1) = 0;
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), s8 *, 2) = 8;
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), s8 *, 3) = 1;
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), u16 *, 4) = (u16) M2C_FIELD((((s16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C) * 0x28) + 0x080CBDD0), u16 *, 4);
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), u16 *, 6) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 0);
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), u16 *, 8) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 2);
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), u16 *, 0xA) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 4);
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), u16 *, 0xC) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 6);
        M2C_FIELD((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28), u16 *, 0xE) = (u16) M2C_FIELD((((s16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C) * 0x28) + 0x080CBDD0), u16 *, 6);
        temp_r0_5_1 = (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m28);
        (((Rec_sub_080221F0_temp_r0_5 *) temp_r0_5_1)->m10) = temp_r0;
        (((Rec_sub_080221F0_temp_r0_5 *) temp_r0_5_1)->m14) = 0;
        { temp_r2 = (0xC00 & (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m0)) | ((((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m22) << 6) + 0x200) | (((u16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m22) + 8) << 0xC)); }
        (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m0) = temp_r2;
        (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m0) = (u16) (temp_r2 | *(u16 *)0x020278B2);
        (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m1C) = 0x8000000A;
        (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m14) = (s32) ((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m8) - ((*(s32 *)(0x02023108 + ((*(u8 *)0x02027898 + 1) << 6)) + 0x8000) & 0xFFFF0000));
        (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m18) = (s32) ((((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->mC) - ((*(s32 *)(0x0202310C + ((*(u8 *)0x02027898 + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000));
        temp_r0_5 = temp_r0_2 + 0x48;
        (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m48) = 0;
        (((Rec_sub_080221F0_temp_r0_6 *) temp_r0_5)->m2) = 0;
        (((Rec_sub_080221F0_temp_r0_6 *) temp_r0_5)->m4) = 0;
        temp_r2 = 0;
loop_7:
        temp_r0_7 = sub_08016190();
        { s32 __repair_sum; __repair_sum = (temp_r2 * 4) + (s32) (temp2 = temp_r0_5 + 0x34); temp_r4 = (void *) __repair_sum; }
        *temp_r4 = temp_r0_7;
        if (temp_r0_7 == NULL) {
            goto block_5;
        }
        (((Rec_sub_080221F0_temp_r0_7 *) temp_r0_7)->m1) = 0;
        M2C_FIELD(*temp_r4, s8 *, 2) = 8;
        M2C_FIELD(*temp_r4, s8 *, 3) = 1;
        M2C_FIELD(*temp_r4, u16 *, 4) = (u16) M2C_FIELD((((s16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C) * 0x28) + 0x080CBDD0), u16 *, 4);
        do { do { temp = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 0); } while (0);            dead_count_0++;
            dead_count_1++;
            dead_count_2++;
            dead_count_3++;
 } while (0);
        M2C_FIELD(*temp_r4, u16 *, 6) = temp;
        M2C_FIELD(*temp_r4, u16 *, 8) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 2);
        M2C_FIELD(*temp_r4, u16 *, 0xA) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 4);
        M2C_FIELD(*temp_r4, u16 *, 0xC) = (u16) M2C_FIELD((void *)0x080CE830, u16 *, 6);
        temp_r2 += 1;
        M2C_FIELD(*temp_r4, u16 *, 0xE) = (u16) M2C_FIELD((((s16) (((Rec_sub_080221F0_temp_r0_2 *) temp_r0_2)->m1C) * 0x28) + 0x080CBDD0), u16 *, 6);
        temp_r0_8 = *temp_r4;
        (((Rec_sub_080221F0_temp_r0_8 *) temp_r0_8)->m10) = temp_r0;
        (((Rec_sub_080221F0_temp_r0_8 *) temp_r0_8)->m14) = 0;
        if (temp_r2 > 1) {
            (((Rec_sub_080221F0_temp_r0 *) temp_r0)->m28) = 0x29;
            sub_080227D4(arg0, temp_r0);
            (((Rec_sub_080221F0_arg0 *) arg0)->m2) = (u16) ((((Rec_sub_080221F0_arg0 *) arg0)->m2) | 0x1000);
            M2C_FIELD((((((Rec_sub_080221F0_arg0 *) arg0)->m22) * 2) + arg0), s8 *, 0x19) = 0;
            sub_080C31E4(arg0 + 0x18, arg0 + 0x22, *(s32 *)0x08671BB0);
            return;
        }
        goto loop_7;
    }
block_1:
    sub_0802279C(arg0);
block_5:
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x24)(arg0);
}
