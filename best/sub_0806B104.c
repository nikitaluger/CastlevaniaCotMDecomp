extern u8 D_02025368[];
extern u8 D_02025FF0[];
extern u8 D_02021E90[];

struct Row {
    u8 _0[8];
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    u8 _18[0x40];
};
extern struct Row D_080E03A0[];

typedef struct Rec_sub_0806B104_a {
    u8 pad0[0x2];
    u16 m2;
} Rec_sub_0806B104_a;
s32 sub_0806B104(Rec_sub_0806B104_a *a, u8 *b_in, u8 *c) {
  u8 * b;
    u8 *p68 = D_02025368;
    u8 *p25 = D_02025FF0;
    s32 f40;
    s32 val;
  b = b_in;

    if (*(u32 *)(p25 + 0x24) != 0) {
        if ((*(u16 *)(p25 + 0x28) & 0x30) != 0)
            goto B142;
        f40 = *(s32 *)(b + 0x40);
        goto B188;
    } else {
        int temp;
        temp = *(u16 *)(D_02021E90 + 0x146C) & 0x30;
        f40 = *(s32 *)(b + 0x40);
        if (temp == 0)
            goto B188;
    }
B142:
    f40 = *(s32 *)(b + 0x40);
    if (*(s32 *)(b + 0x64) <= 0x0F) {
        if (f40 != 0) {
            if (*(u8 *)(p25 + 0x14ED) != 0x35) {
                if (*(u8 *)(p68 + 0x3C7) != 0 || *(u32 *)(D_02025FF0 + 0x10) != 0) {
                    *(u32 *)(b + 0x68) = 0;
                    *(u32 *)(b + 0x60) = 0;
                    goto B184;
                }
            }
        }
    }
    *(u32 *)(b + 0x68) = 1;
B184:
    *(u32 *)(b + 0x64) = 0;
B188:
    *(s32 *)(b + 0x64) = *(s32 *)(b + 0x64) + 1;
    if (f40 == 0) {
        if (*(s32 *)(b + 0x68) == 0)
            val = D_080E03A0[*(s32 *)(b + 0x44)].f14;
        else
            val = D_080E03A0[*(s32 *)(b + 0x44)].f10;
    } else {
        if (*(s32 *)(b + 0x68) == 0)
            val = D_080E03A0[*(s32 *)(b + 0x44)].f0C;
        else
            val = D_080E03A0[*(s32 *)(b + 0x44)].f08;
    }
    *(u32 *)(c + 0x08) = 0;
    if (*(u32 *)(p25 + 0x24) != 0) {
        if ((*(u16 *)(p25 + 0x2A) & 0x10) != 0)
            goto B208;
    } else {
        if ((*(u16 *)(D_02021E90 + 0x146E) & 0x10) != 0)
            goto B208;
    }
    if (*(u32 *)(p25 + 0x24) != 0) {
        if ((*(u16 *)(p25 + 0x2A) & 0x20) != 0)
            goto B24E;
    } else {
        if ((*(u16 *)(D_02021E90 + 0x146E) & 0x10) != 0)
            goto B24E;
    }
    *(u32 *)(b + 0x68) = 1;
    return 0;
B208:
    *(s32 *)(c + 0x08) = val;
    if (*(s32 *)(b + 0x124) == 0)
        a->m2 &= 0xFFEF;
    return 1;
B24E:
    *(s32 *)(c + 0x08) = -val;
    if (*(s32 *)(b + 0x124) == 0)
        a->m2 |= 0x10;
    return 1;
}
