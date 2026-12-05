typedef struct {
    s32 x;
    s32 y;
    u8 pad[0x40];
} Node;

s32 sub_080067B8(s32 arg0, s32 arg1)
{
    Node *p;
    s32 i;
    s32 count;
    s32 a;
    s32 b;
    s32 s;

    count = arg1 - arg0 + 1;
    if (arg0 <= arg1) {
        p = (Node *)((u8 *)0x020227EC + (arg0 * 9) * 8 + 0x40);
        for (i = arg0; i <= arg1; i++) {
            a = p->x;
            b = p->y;
            s = a + b;
            p->x = s;
            if (b < 0) {
                if (s <= 0) {
                    p->x = 0;
                }
            } else if (s > 0x00FFFFFF) {
                p->x = 0x01000000;
            }
            p = (Node *)((u8 *)p + 0x48);
        }
    }
    sub_08006680(arg0, arg1);
    if (count == 0) {
        return 1;
    }
    return 0;
}
