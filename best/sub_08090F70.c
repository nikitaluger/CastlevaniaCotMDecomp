
extern u8 gGameStatus[];
extern u8 D_08100470[];
extern u8 D_08100480[];
extern u8 D_08100490[];
extern u8 D_081004A0[];
extern u8 D_081004C0[];
extern u8 D_081004C8[];
extern u8 D_081004E8[];
extern u8 D_081004F8[];
extern u8 D_08100518[];
extern u8 D_08100540[];
extern u8 D_08100550[];
extern u8 D_08100570[];
extern u8 D_08100578[];
extern u8 D_081005A0[];

void *sub_08090F70(void *arg0)
{
    u8 *p = (u8 *)arg0;
    void **pp = (void **)(p + 0xAC);
    void *r2 = *pp;
    u8 idx = *(gGameStatus + 0x94);
    u8 *base;

    switch (idx) {
    case 0:  base = D_08100470; break;
    case 1:  base = D_08100480; break;
    case 2:  base = D_08100490; break;
    case 3:  base = D_081004A0; break;
    case 4:  base = D_081004C0; break;
    case 5:  base = D_081004C8; break;
    case 6:  base = D_081004E8; break;
    case 7:  base = D_081004F8; break;
    case 8:  base = D_08100518; break;
    case 9:  base = D_08100540; break;
    case 10: base = D_08100550; break;
    case 11: base = D_08100570; break;
    case 12: base = D_08100578; break;
    case 13: base = D_081005A0; break;
    default:
        return (void *)0; /* placeholder */
    }

    {
        u8 *inner = *(u8 **)((u8 *)r2 + 4);
        u16 val = *(u16 *)(inner + 6);
        return base + (val << 3);
    }
}
