extern u16 D_080CF3C4[];
extern u16 D_080CF3CC[];
extern u16 D_080CF3D4[];
struct StDDF0 { u8 pad[0x28]; u8 * volatile field28; };
void sub_0803DDF0(void *arg0, void *arg1) {
    struct StDDF0 *st = arg1;
    u16 *tbl = D_080CF3C4;
    u16 val = *(u16 *)((u8 *)arg0 + 0x28);
    switch (val - 8) {
    case 0:
    case 3:
    case 6:
    case 12:
    case 15:
    case 18:
        tbl = D_080CF3CC;
        break;
    case 9:
        tbl = D_080CF3D4;
        break;
    }
    *(u16 *)(st->field28 + 6) = tbl[0];
    *(u16 *)(st->field28 + 8) = tbl[1];
    *(u16 *)(st->field28 + 0xA) = tbl[2];
    *(u16 *)(st->field28 + 0xC) = tbl[3];
}
