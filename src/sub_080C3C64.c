extern u32 D_030026B8;
extern u32 D_03002690;
extern u32 D_03002924;
extern u32 D_030026C0[];
void sub_080C3C64(u32 arg0, u32 arg1)
{
    u32 *cntp = &D_030026B8;
    u32 *maxp = &D_03002690;
    u32 idx = *cntp;
    if (idx < *maxp) {
        u32 entry;
        u32 slot;
        u32 base;
        entry = D_03002924 + (idx << 3);
        *(u32 *)entry = arg0;
        base = (u32)D_030026C0;
        slot = base + (arg1 << 2);
        *(u32 *)(entry + 4) = *(u32 *)slot;
        *(u32 *)slot = entry;
        *cntp = idx + 1;
    }
}
