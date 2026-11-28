extern void sub_080B1960(void *, void *);
extern s32 sub_080B318C(void *);
extern void sub_080B317C(s32);
extern void sub_080B2FFC(s32);
extern void sub_080B63E8(void *, void *, s32, s32);

void sub_080B1350(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *state = *(u8 **)(self + 0x3C);
    u8 *p48 = state + 0x48;
    u8 *script = *(u8 **)(self + 0x4C);
    s32 flag = 0;
    s32 x, y;
    s32 dir;

    sub_080B1960(state, script);
    if (sub_080B318C(actor) != 0) {
        sub_080B317C((s32)actor);
    }
    p48[5] = (u8)(p48[5] + 1);
    if ((u8)p48[5] == 100) {
        p48[5] = 0;
        sub_080B2FFC((s32)actor);
    }

    dir = (s8)script[0x35];
    *(s32 *)(state + 0x10) = dir << 15;
    *(s32 *)(state + 0x14) = 0;

    if (dir != -1) {
        x = *(s32 *)(state + 8);
        if (x > 0x1000000) {
            y = *(s32 *)(state + 0xC);
            if (y > 0x1480000) goto L140C;
        }
        if (x > 0x00FFFFFF) goto done;
        y = *(s32 *)(state + 0xC);
        if (y <= 0x0177FFFF) {
            *(s32 *)(state + 0x14) = 0x4000;
            goto done;
        }
        if (y <= 0x1780000) goto done;
        flag = 1;
        goto done;
    } else {
        x = *(s32 *)(state + 8);
        y = *(s32 *)(state + 0xC);
        if (x > 0x00FFFFFF) goto L140C;
        if (y <= 0x1480000) goto L140C;
        *(s32 *)(state + 0x14) = 0xFFFFC000;
        goto done;
    }
L140C:
    if (x > 0x1000000) { flag = 1; goto done; }
    y = *(s32 *)(state + 0xC);
    if (y > 0x0177FFFF) { *(s32 *)(state + 0x14) = 0x4000; goto done; }
    flag = 1;
done:
    sub_080B2FFC((s32)state);
    if (flag != 0) {
        s32 off = self[0x22] * 2;
        *(u8 *)(self + off + 0x17) = 0;
        sub_080B63E8(self + 0x18, self + 0x22, *(s32 *)(self + 0x22), 2);
    }
}
