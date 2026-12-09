struct Base020279D0 { u32 f0; u8 *f4; };

u8 *sub_080167EC(u32 key)
{
    u8 *node;
    u8 *obj;

    node = ((struct Base020279D0 *)0x020279D0)->f4;
    while (node != 0) {
        obj = *(u8 **)node;
        if (*(u32 *)(obj + 4) == key) {
            return obj;
        }
        node = *(u8 **)(node + 4);
    }
    return 0;
}
