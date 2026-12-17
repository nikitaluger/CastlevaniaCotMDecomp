extern void sub_080BFB68(void *p);

void sub_080BFB88(void *arg0, void *arg1) {
    void *r4 = *(void **)((u8 *)arg1 + 0x20);
    while (r4 != NULL) {
        u8 r1 = *(u8 *)r4;
        if (0xC7 & r1) {
            *(u8 *)r4 = r1 | 0x40;
        }
        sub_080BFB68(r4);
        r4 = *(void **)((u8 *)r4 + 0x34);
    }
    ((u8 *)arg1)[0] = 0;
}
