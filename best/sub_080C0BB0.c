typedef struct {
    char pad0[0x8];
    u8 m8;
    char pad9[0x1B];
    u16 m24;
    u16 m26;
    u16 m28;
    char pad2A[0x2];
    void *m2C;
} RecO;
void sub_080C0020(void *, u8 *);
void sub_080C0BB0(void *arg0) {
    u16 mask;
    u32 c;
    u32 v;
    u32 w;
    s32 count;
    u8 fl;
    u8 *p;
    u8 *p2;
    s32 count2;
    u16 f24;
    f24 = ((RecO *)arg0)->m24;
    if (f24 != 0) {
        c = ((RecO *)arg0)->m26 - 1;
        ((RecO *)arg0)->m26 = (u16)c;
        mask = 0xFFFF;
        if ((c << 16) == 0) {
            v = ((RecO *)arg0)->m28 - 0x10;
            ((RecO *)arg0)->m28 = (u16)v;
            w = v & mask;
            if ((s32)w << 16 <= 0) {
                count = ((RecO *)arg0)->m8;
                p = ((RecO *)arg0)->m2C;
                if (count > 0) {
                    do {
                        sub_080C0020(arg0, p);
                        *p = 0;
                        count -= 1;
                        p += 0x50;
                    } while (count > 0);
                }
            } else {
                ((RecO *)arg0)->m26 = f24;
                count2 = ((RecO *)arg0)->m8;
                p2 = ((RecO *)arg0)->m2C;
                if (count2 > 0) {
                    do {
                        fl = *p2;
                        if (fl & 0x80) {
                            *(s8 *)(p2 + 0x13) = (s8)(((RecO *)arg0)->m28 >> 2);
                            *p2 = fl | 3;
                        }
                        count2 -= 1;
                        p2 += 0x50;
                    } while (count2 > 0);
                }
            }
        }
    }
}
