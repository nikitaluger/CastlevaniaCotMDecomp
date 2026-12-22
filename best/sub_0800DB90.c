extern void sub_08005E80(u16 snd);
extern s32 sub_0800FF3C(s32 id);
extern void sub_0806D930(u8 *a);
extern void sub_0800F124(s32 a);
extern void sub_0800F1D8(s32 a, s32 b);
extern void sub_0800F3C8(s32 a, s32 b);
extern void loadEquippedItemTiles(void);
extern void drawRecordPanel(void);
extern void loadStateGraphicsSet(u8 *a);
extern void sub_0800EDAC(s32 a);
extern void loadMenuGfx(s32 a);
extern void copyBytes(u8 *src, u8 *dst, s32 n);
extern void invokeScriptStep(u8 *a, u8 *b, u32 fn);
extern void sub_080C31E4(u8 *a, u8 *b, u32 fn);
extern void sub_080C31E8(u8 *a, u8 *b, u32 fn, s32 c);
extern void sub_080C31E0(u8 *a, u32 fn);

s32 sub_0800DB90(u8 *obj)
{
    u8 *gs;      /* gGameStatus 0x02025368 */
    u8 *ms;      /* gMenuState  0x020278D0 */

    u8 *e;
    s32 ix;      /* the argument (r8) */
    s32 st;      /* *(s8 *)(hi + ix) */
    u8 c;
    u8 *p;
    s32 w;
    u8 *q;
    s32 v;

    gs = (u8 *)0x02025368;
    ms = (u8 *)0x020278D0;
    ix = (s32)obj;
    st = *(s8 *)((gs + 0x6A) + ix);
    p = (u8 *)(ms + 0x73 + st * 32 + (*(u8 *)(gs + 0x6B + ix + st * 32)) + ix);

    if (ix <= 2) {
        sub_08005E80(0x137);
        if (p == 0) {
            if (st == 0) {
                v = 0x0306;
                q = ms + v;
                e = (u8 *)(ms + 0x384);
                e[*q]++;
                goto after_switch;
            }
            if (st == 1) {
                v = 0x0307;
                q = ms + v;
                e = (u8 *)(ms + 0x384);
                e[*q]++;
                goto after_switch;
            }
            if (st == 2) {
                v = 0x308;
                q = ms + v;
                e = (u8 *)(ms + 0x384);
                e[*q]++;
                goto after_switch;
            }
            goto after_switch;
        } else {
            if (st == 0) {
                v = 0x0306;
                q = ms + v;
                e = (u8 *)(ms + 0x384);
                e[*q]++;
                *(u8 *)(ms + 0x42) = *p;
                goto after_switch;
            }
            if (st == 1) {
                v = 0x0307;
                q = ms + v;
                e = (u8 *)(ms + 0x384);
                e[*q]++;
                *(u8 *)(ms + 0x43) = *p;
                goto after_switch;
            }
            if (st == 2) {
                v = 0x308;
                q = ms + v;
                e = (u8 *)(ms + 0x384);
                e[*q]++;
                *(u8 *)(ms + 0x44) = *p;
                goto after_switch;
            }
            goto after_switch;
        }
    }

    if (ix != 3) {
        goto after_switch;
    }
    if (sub_0800FF3C(ix) == 0) {
        sub_08005E80(0x140);
    } else {
        e = (u8 *)(ms + 0x384);
        e[p - ms]--;
        sub_08005E80(0x137);
    }
    e = (u8 *)(ms + 0x2C4);
    sub_0806D930(e);
    copyBytes(ms, e, 0x48);

after_switch:
    sub_0800F124((u8)ix);
    if (ix == 1) {
        sub_0800F124(2);
    } else if (ix == 2) {
        sub_0800F124(1);
    }
    q = ms + 0x69;
    st = (*q + 1) & 1;
    *q = (u8)st;
    sub_0800F1D8((ix >> 24) & 0xFF, *q);
    sub_0800F3C8(*q, 0);
    loadEquippedItemTiles();
    drawRecordPanel();
    loadStateGraphicsSet((u8 *)0x060072B2);
    if (*(u8 *)(ms + 0xF3 + ix) != 0) {
        sub_0800EDAC(0);
        c = *(u8 *)(gs + 0x6B + ix + st * 32);
        w = (s32)((s8)c) + ((s32)ix << 5);
        loadMenuGfx(*(u8 *)(ms + 0x73 + w + ix));
        *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25) = 0;
        sub_080C31E4(obj + 0x18, obj + 0x22, *(u32 *)0x08671BC0);
        e = (u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25);
        *e = *e + 1;
        q = obj + 0x18 + *(s16 *)(obj + 0x22) * 2;
        c = *q;
        sub_080C31E0(obj, *(u32 *)((*(u32 *)(obj + 20)) + (c << 2)));
    } else {
        e = (u8 *)(*(u32 *)(ms + 0x48));
        if (e != 0) {
            sub_080C31E0(obj, *(u32 *)(e + 0x24));
        }
        *(u32 *)(ms + 0x48) = (u32)obj;
        sub_0800EDAC(1);
        loadMenuGfx(0xFF);
        *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25) = (u8)p;
        sub_080C31E8(obj + 0x18, obj + 0x22, *(u32 *)0x08671BD0, 1);
        e = (u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 25);
        *e = *e + 1;
        q = obj + 0x18 + *(s16 *)(obj + 0x22) * 2;
        c = *q;
        sub_080C31E0(obj, *(u32 *)((*(u32 *)(obj + 20)) + (c << 2)));
    }
    return 0;
}
