extern void playSound(u16);
extern void *spawnVariant2Effect(s32, s32, u16);
extern void *spawnEffectAt(s32, s32, u16);
extern void _call_via_r1(void *, void *);

struct VariantEntry {
    u8 data[0x24];
};
struct VariantTable {
    u8 pre[0x1C];
    struct VariantEntry entries[9];
};
struct Case1Table {
    u8 pre[0x40];
    s32 v;
};
struct IndexedEntry { s32 v; u8 rest[0x20]; };
struct IndexedTable3 {
    u8 pre[0x1C];
    struct IndexedEntry entries[9];
};
extern struct VariantTable D_080CFBF8;

void sub_08056ACC(u8 *obj)
{
    u8 *work = *(u8 **)(obj + 0x3C);
    u8 *r4 = work + 0x48;
    s32 r3;

    playSound(0x189);
    r3 = r4[9];
    switch (r3) {
    case 1:
        spawnVariant2Effect(*(s32 *)(work + 8), *(s32 *)(work + 0xC) + ((struct Case1Table *)&D_080CFBF8)->v, 8);
        break;
    case 2:
    case 3:
        spawnEffectAt(*(s32 *)(work + 8), *(s32 *)(work + 0xC) + ((struct IndexedTable3 *)&D_080CFBF8)->entries[r3].v, 8);
        break;
    }
    _call_via_r1(obj, *(void **)(obj + 0x24));
}
