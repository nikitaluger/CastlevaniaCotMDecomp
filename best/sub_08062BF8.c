extern s32 sub_080698BC(u8 *, u8 *);
extern void sub_080699F4(u8 *, u8 *, u8 *, u8 *);
extern void sub_08068E28(u8 *, u8 *, u8 *);
extern void sub_08068400(u8 *, u8 *, u8 *);

void sub_08062BF8(u8 *obj)
{
    u8 *st;
    u8 *rec;
    u32 n;

    st = (u8 *)(*(u32 *)(obj + 0x6C) + 4);
    rec = *(u8 **)(obj + 0x38);
    if (sub_080698BC(st, st) != 0) {
        return;
    }
    sub_080699F4(obj, rec, st, st);
    n = *(u32 *)(st + 0x54) + 1;
    *(u32 *)(st + 0x54) = n;
    if (n > 6) {
        if (*(u32 *)(st + 0x4C) == 0) {
            *(u32 *)(st + 0x4C) = 1;
        }
    }
    sub_08068E28(rec, st, st);
}
