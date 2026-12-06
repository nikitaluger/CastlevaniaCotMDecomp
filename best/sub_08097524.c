typedef struct Node Node;

struct Node {
    s32 f0;
    void *f4;
    u8 pad08[0x08];
    s32 f10;
    s16 f14;
    u16 f16;
    s16 f18;
};

void sub_08011344(s32 a, void *b, s32 c, s32 d);
s16 sub_080979EC(void *a);
void sub_080C31E0(void *a, s32 b);
void sub_080C31E8(void *a, void *b, s32 c, s32 d);

void sub_08097524(u8 *arg0)
{
    s32 base;
    u8 *sub;
    Node *node;
    u8 *p;
    s16 r;
    s32 v;
    s32 *list;

    base = *(s32 *)(arg0 + 0x38);
    sub = *(u8 **)(arg0 + 0xAC);
    node = *(Node **)(arg0 + 0x3C);
    p = (u8 *)node + 0x1C;
    r = sub_080979EC(arg0);
    if (r == 1) {
        sub_08011344(base, p, *(s32 *)(0x08100B98 + node->f0 * 4), 0);
        *(u8 *)(*(u8 **)((u8 *)node + 4) + 1) = 0;
        node->f14 = r;
        goto block4;
    }
    if (1 & *(u16 *)(*(u8 **)(sub + 4) + 6)) {
        sub_08011344(base, p, *(s32 *)(0x08100B98 + node->f0 * 4), 0);
        *(u8 *)(*(u8 **)((u8 *)node + 4) + 1) = 0;
        node->f14 = 1;
        node->f18 = 1;
block4:
        *(u8 *)(arg0 + 0x19 + *(s16 *)(arg0 + 0x22) * 2) = 0;
        sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 3, *(s32 *)0x08671BD0);
        *(u8 *)(arg0 + 0x19 + *(s16 *)(arg0 + 0x22) * 2) += 1;
        list = *(s32 **)(arg0 + 0x14);
        sub_080C31E0(arg0, list[*(u8 *)(arg0 + 0x18 + *(s16 *)(arg0 + 0x22) * 2)]);
        return;
    }
    v = node->f10;
    if (v < 0) {
        v += 0xFFFF;
    }
    *(u16 *)(*(u8 **)((u8 *)node + 4) + 6) = (u16)((v >> 16) - 0x1F);
    sub_08011344(base, p, *(s32 *)(0x08100B9A + node->f0 * 4), 0);
    *(u8 *)(arg0 + 0x19 + *(s16 *)(arg0 + 0x22) * 2) = 0;
    sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 1, *(s32 *)0x08671BD0);
    *(u8 *)(arg0 + 0x19 + *(s16 *)(arg0 + 0x22) * 2) += 1;
    list = *(s32 **)(arg0 + 0x14);
    sub_080C31E0(arg0, list[*(u8 *)(arg0 + 0x18 + *(s16 *)(arg0 + 0x22) * 2)]);
}
