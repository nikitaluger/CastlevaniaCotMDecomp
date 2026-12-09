

extern void sub_08005258(void *);
extern s32 sub_080056D0(s32, s32);
extern s32 isWorldPointVisible(s32, s32, s32);
extern u8 *createChildObject(void *, s32);

void sub_080050E4(u8 *a, u32 b, u32 c, u32 flags)
{
    s32 row;
    s32 rowLo;
    s32 rowHi;
    s32 col;
    s32 colLo;
    s32 colHi;
    s32 k;
    s32 cnt;
    u8 *ent;
    s32 ok;
    u8 *p;

    do { if (flags != 0) {
        col = c >> 28;
        sub_08005258(a);
        row = b >> 28;
    } else {
        row = b >> 25;
        col = c >> 25;
    } } while (0);
    colLo = 0;
    if (col > 0) {
        colLo = col - 1;
    }
    colHi = *(u32 *)0x02025FE4 - 1;
    if (col < colHi) {
        col++;
        colHi = col;
    }
    rowLo = 0;
    if (row > 0) {
        rowLo = row - 1;
    }
    rowHi = *(u32 *)0x02025FDC - 1;
    if (row < rowHi) {
        row++;
        rowHi = row;
    }
    for (row = rowLo; row <= rowHi; row++) {
        for (col = colLo; col <= colHi; col++) {
            ent = *(u8 **)(*(u32 *)0x02025BC4 + ((*(u32 *)0x02025FE4 * row) << 3) + col * 8);
            cnt = *(s32 *)(*(u32 *)0x02025BC4 + ((*(u32 *)0x02025FE4 * row) << 3) + (col << 3) + 4);
            for (k = 0; k < cnt; k++) {
                if ((*(u32 *)(0x02025BD0 + (col << 2) + (row << 6)) & (1u << k)) != 0) {
                    goto next;
                }
                if (*(s16 *)(ent + 2) != 0) {
                    if ((*(u32 *)(0x02025BA0 + ((*(u16 *)(ent + 2) & 0xE0) >> 3)) & (1u << (*(u16 *)(ent + 2) & 0x1F))) == 0) {
                        goto next;
                    }
                }
                if (flags == 0) {
                    ok = sub_080056D0(*(s16 *)(ent + 4) << 16, *(s16 *)(ent + 6) << 16);
                } else {
                    ok = isWorldPointVisible(*(s16 *)(ent + 4) << 19, *(s16 *)(ent + 6) << 19, *(s16 *)(ent + 8) << 19);
                }
                if (ok == 0) {
                    goto next;
                }
                p = createChildObject(a, *(s16 *)ent);
                if (p == 0) {
                    goto next;
                }
                *(u32 *)(p + 0x4C) = (col << 8) | row | (k << 16);
                *(u32 *)(0x02025BD0 + (col << 2) + (row << 6)) |= (1u << k);
            next:
                ent += 12;
            }
        }
    }
}


