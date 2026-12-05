
struct S8D330_ws { u8 pad[0x1874]; void *p1874; };
extern struct S8D330_ws gMainWorkspace;
s32 sub_0808D330(void) {
    void *node = *(void **)((u8 *)gMainWorkspace.p1874 + 0x30);
    if (node != 0) {
        do {
            if (*(s16 *)node == 0x212)
                return 0;
            node = *(void **)((u8 *)node + 0x2C);
        } while (node != 0);
    }
    return 1;
}
