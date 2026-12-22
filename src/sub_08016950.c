struct EffectPool {
    u8 _pad[4];
    s32 registryHead;
    s32 activeHead;
};
extern struct EffectPool gObjectRegistry;
extern s32 D_02020BC4;
extern s32 D_02020BCC;

u32 sub_080168F8(void);
void sub_080168C4(void);

void sub_08016950(void)
{
    u32 key;
    s32 node;

    key = sub_080168F8();
    if (key == 0) {
        sub_080168C4();
        return;
    }
    node = gObjectRegistry.activeHead;
    while (node != 0) {
        if (*(u32 *)node == key) {
            D_02020BC4 = node;
            D_02020BCC = node;
            return;
        }
        node = *(s32 *)(node + 4);
    }
}
