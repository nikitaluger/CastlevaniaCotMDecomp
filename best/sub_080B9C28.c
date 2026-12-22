#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

M2C_UNK sub_08007E24(s32);                          /* extern */
M2C_UNK sub_08013AC4(void *);                       /* extern */
s32 sub_08013B5C(u16 *, void *);                    /* extern */
M2C_UNK sub_08013C8C(void *, u16 *);                /* extern */
M2C_UNK sub_080142C0(void *, void *);               /* extern */
M2C_UNK sub_08097F88(s32, u16 *, void *, void *);   /* extern */
M2C_UNK sub_08098338(s32, u16 *);                   /* extern */
M2C_UNK sub_08098748(s32);                          /* extern */
M2C_UNK sub_08098764(u16 *, void *, s32);           /* extern */
M2C_UNK applyPoseTable(s32, void *, void **);         /* extern */
M2C_UNK sub_080BE550(s32, s32, void *);             /* extern */
M2C_UNK sub_080BE8B8(s32);                          /* extern */
M2C_UNK sub_080C31E0(void *, s32);                  /* extern */
M2C_UNK sub_080C31E4(void *, void *, s32);          /* extern */

void sub_080B9C28(void *arg0) {
    u16 *unk38;
    u8 *p;
    void **arr;
    s32 unk4C;
    u32 i;
    void **q;
    u8 *t;

    unk38 = M2C_FIELD(arg0, u16 **, 0x38);
    p = M2C_FIELD(arg0, u8 **, 0x3C);
    arr = (void **)(p + 0x48);
    unk4C = M2C_FIELD(arg0, s32 *, 0x4C);
    *unk38 = (0xFFF & *unk38) | ((M2C_FIELD(p, u16 *, 0x22) + 8) << 0xC);
    sub_08097F88(3, unk38, p, M2C_FIELD(p, void **, 0x28));
    if ((M2C_FIELD(arr, s32 *, 0x3C) != 1) && ((u32) M2C_FIELD(p, u32 *, 0x18) <= (u32) M2C_FIELD(arr, u32 *, 0x38))) {
        M2C_FIELD(arr, s32 *, 0x3C) = 1;
        sub_080BE550(M2C_FIELD(arr, s32 *, 0x20), 0, p);
        sub_08098748(unk4C);
        sub_080BE8B8(M2C_FIELD(arr, s32 *, 0x34));
    }
    sub_080142C0(arg0, M2C_FIELD(p, void **, 0x28));
    i = 0;
    q = arr;
    do {
        sub_080142C0(arg0, *q++);
        i += 1;
    } while (i <= 4U);
    if (1 & M2C_FIELD(p, u16 *, 0)) {
        sub_08013AC4(arg0);
        sub_08007E24(0xBC);
        M2C_FIELD(M2C_FIELD(p, void **, 0x28), s8 *, 1) = 0;
        {
            void **q2;
            i = 0;
            q2 = arr;
            do {
                M2C_FIELD(*q2++, s8 *, 1) = 0;
                i += 1;
            } while (i <= 4U);
        }
        M2C_FIELD((M2C_FIELD(arg0, s16 *, 0x22) * 2) + arg0, s8 *, 0x19) = 0;
        {
            u8 *a18;
            a18 = arg0 + 0x18;
            sub_080C31E4(a18, arg0 + 0x22, *(s32 *)0x08671BB0);
            t = (u8 *)M2C_FIELD(arg0, s16 *, 0x22);
            t = (u8 *)((s32)t * 2);
            t = t + (u32)arg0;
            M2C_FIELD(t, u8 *, 0x19) = (u8) (M2C_FIELD(t, u8 *, 0x19) + 1);
            sub_080C31E0(arg0, *(s32 *)((*(u8 *)(a18 + (M2C_FIELD(arg0, s16 *, 0x22) << 1)) * 4) + M2C_FIELD(arg0, s32 *, 0x14)));
        }
        return;
    }
    if (sub_08013B5C(unk38, p) == 0) {
        u8 *a18;
        s32 idx;
        M2C_FIELD(arg0, s32 *, 0x14) = 0x086705B8;
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x22) + 1);
        t = (u8 *)M2C_FIELD(arg0, s16 *, 0x22);
        t = (u8 *)((s32)t * 2);
        t = t + (u32)arg0;
        M2C_FIELD(t, u8 *, 0x19) = (u8) (M2C_FIELD(t, u8 *, 0x19) + 1);
        idx = M2C_FIELD(arg0, s16 *, 0x22) * 2;
        a18 = arg0 + 0x18;
        sub_080C31E0(arg0, *(s32 *)((*(u8 *)(a18 + idx)) * 4 + M2C_FIELD(arg0, s32 *, 0x14)));
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x22) - 1);
    }
    sub_08098764(unk38, p, unk4C);
    applyPoseTable(unk4C, p, arr);
    sub_08098338(0x19, unk38);
    sub_08013C8C(arg0, unk38);
}
