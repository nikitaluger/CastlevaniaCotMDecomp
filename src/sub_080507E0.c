extern u16 gObjectKindEffectAffineParams[];

struct Unk507E0 {
    u8 pad[0x28];
    u16 * volatile field;
};

void sub_080507E0(u8 *arg0, struct Unk507E0 *arg1) {
    register u16 *src = gObjectKindEffectAffineParams;
    u16 v = *(u16 *)(arg0 + 0x28);

    switch (v) {
    case 0x33:
    case 0x39:
    case 0x3B:
    case 0x3D:
        ((u8 *)arg1->field)[1] &= 0xFA;
        break;
    case 0x34:
        src = gObjectKindEffectAffineParams + 4;
        break;
    case 0x36:
        src = gObjectKindEffectAffineParams + 8;
        break;
    }

    arg1->field[3] = src[0];
    arg1->field[4] = src[1];
    arg1->field[5] = src[2];
    arg1->field[6] = src[3];
}
