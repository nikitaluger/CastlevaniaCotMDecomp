extern u16 D_080CE9C0[];
extern u16 D_080CE9C8[];
extern u16 D_080CE9D0[];
extern u16 D_080CE9D8[];
extern u16 D_080CE9E0[];
struct StB178 { u8 pad[0x28]; u8 * volatile field28; };
void applyAnimationOffsetTable(void *arg0, void *arg1) {
    struct StB178 *st = arg1;
    u16 *tbl = D_080CE9C0;
    u16 idx = *(u16 *)((u8 *)arg0 + 0x28);
    switch (idx) {
    case 10:
        tbl = D_080CE9C8;
        break;
    case 13:
        tbl = D_080CE9D0;
        break;
    case 16:
    case 20:
        tbl = D_080CE9D8;
        break;
    case 0:
        tbl = D_080CE9E0;
        break;
    }
    *(u16 *)(st->field28 + 6) = tbl[0];
    *(u16 *)(st->field28 + 8) = tbl[1];
    *(u16 *)(st->field28 + 0xA) = tbl[2];
    *(u16 *)(st->field28 + 0xC) = tbl[3];
}
