extern u8 D_08106DCC[];
extern u8 D_08106E38[];
void sub_080C0ABC(s32 *, u32);

void sub_080C046C(u32 a0)
{
    u32 off;
    u8 *records;
    u8 *entries;
    u8 *entry;
    s32 *rec;
    u32 v;
    s32 second;

    off = a0 << 16;
    records = D_08106DCC;
    entries = D_08106E38;
    off >>= 13;
    entry = entries + off;
    rec = *(s32 **)(records + *(u16 *)(entry + 4) * 12);
    v = *rec;
    if (v != *(u32 *)entry) {
        sub_080C0ABC(rec, *(u32 *)entry);
    } else {
        second = *(s32 *)((u8 *)rec + 4);
        if (*(u16 *)((u8 *)rec + 4) == 0 || second < 0) {
            sub_080C0ABC(rec, v);
        }
    }
}
