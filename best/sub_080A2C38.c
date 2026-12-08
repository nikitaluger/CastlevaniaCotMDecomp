extern s32 sub_080A2E38(s32);
extern s32 sub_08005820(s32);
extern void sub_080A2E74(void);

void sub_080A2C38(u8 *self)
{
    u8 *slotbase;
    s32 *p;
    s32 *q;
    s32 i;
    s32 j;
    s32 off;
    u32 base2;
    s32 *tp;
    s32 *cur;
    s32 *up;
    u8 *flagp;
    s32 cnt;
    s32 max;
    s32 pick;
    s32 seen;

    slotbase = *(u8 **)(self + 0x3C);
    p = (s32 *)(slotbase + 0x48);
    i = 0;
    q = (s32 *)(slotbase + 0x74);
    cur = p;
    for (; i <= 10; i++) {
        off = i << 2;
        base2 = (u32)((u8 *)p + 0x2C);
        tp = (s32 *)(base2 + off);
        if (*tp != 0) {
            (*tp)--;
            if (*tp == 0) {
                *cur = sub_080A2E38(i);
            }
        }
        cur++;
    }
    flagp = self + 0x4C;
    if (*flagp != 0) {
        cnt = 0;
        tp = p;
        for (i = 10; i >= 0; i--) {
            if (*tp != 0) {
                cnt++;
            }
            tp++;
        }
        for (i = 0; (u32)i < *(u32 *)(self + 0x5C); i++) {
            pick = sub_08005820(cnt);
            seen = -1;
            for (j = 0; j <= 10; j++) {
                up = (s32 *)((u32)p + (j << 2));
                if (*up != 0) {
                    seen++;
                    if (pick == seen) {
                        sub_080A2E74();
                        *up = 0;
                        *(s32 *)((u32)q + (j << 2)) = 0x5A;
                        break;
                    }
                }
            }
            cnt--;
        }
        *flagp = 0;
    }
}
