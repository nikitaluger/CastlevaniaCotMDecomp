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
    u8 *flagp;
    s32 cnt;
    s32 max;
    s32 pick;
    s32 seen;

    slotbase = *(u8 **)(self + 0x3C);
    p = (s32 *)(slotbase + 0x48);
    q = (s32 *)(slotbase + 0x74);
    for (i = 0; i <= 10; i++) {
        off = i << 2;
        base2 = (u32)((u8 *)p + 0x2C);
        tp = (s32 *)(off + base2);
        if (*tp != 0) {
            (*tp)--;
            if (*tp == 0) {
                p[i] = sub_080A2E38(i);
            }
        }
    }
    flagp = self + 0x4C;
    if (*flagp != 0) {
        cnt = 0;
        max = *(s32 *)(self + 0x5C);
        for (i = 10; i >= 0; i--) {
            if (p[i] != 0) {
                cnt++;
            }
        }
        for (i = 0; i < max; i++) {
            pick = sub_08005820(cnt);
            seen = -1;
            for (j = 0; j <= 10; j++) {
                if (p[j] != 0) {
                    seen++;
                    if (seen == pick) {
                        sub_080A2E74();
                        p[j] = 0;
                        q[j] = 0x5A;
                        break;
                    }
                }
            }
            cnt--;
        }
        *flagp = 0;
    }
}
