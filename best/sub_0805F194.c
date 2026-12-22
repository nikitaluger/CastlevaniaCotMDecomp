extern u8 gGameStatus[];
extern u32 *D_080D9A40[];
extern u16 D_020279E0;
extern u16 D_020279E4;
extern s32 allocWorkSlot(u8 *entity, s32 heapId, s32 size, s32 slot);
extern s32 isGameStatusFlagSet(s32 flag);
extern void setGameStatusBit(s32 flag);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);

void sub_0805F194(u8 *obj) {
    u8 *gs = gGameStatus;
    u8 *state;
    u32 anim;
    u32 v;
    u32 zero;
    u32 *tbl;
    u8 *p18;
    int temp;

    allocWorkSlot(obj, 0, 12, 0);
    state = (u8 *)(*(u32 *)(obj + 0x3c));
    state[6] = gs[0x94];
    do { state[7] = gs[0x95]; } while (0);
    anim = (u32)((u8 *)D_080D9A40[state[6]] + state[7] * 28);
    *(u32 *)state = anim;
    D_020279E4 = *(u16 *)(anim + 0x18);
    D_020279E0 = 0x3f - D_020279E4;

    if (gs[0x94] == 8) {
    switch (gs[0x95] - 2) {
    case 0:
        if (!isGameStatusFlagSet(0x2b)) setGameStatusBit(0x2b);
        break;
    case 1:
        if (!isGameStatusFlagSet(0x2c)) setGameStatusBit(0x2c);
        break;
    case 4:
        if (!isGameStatusFlagSet(0x2d)) setGameStatusBit(0x2d);
        break;
    case 6:
        if (!isGameStatusFlagSet(0x2e)) setGameStatusBit(0x2e);
        break;
    case 17:
        if (!isGameStatusFlagSet(0x30)) setGameStatusBit(0x30);
        break;
    case 20:
        if (!isGameStatusFlagSet(0x2f)) setGameStatusBit(0x2f);
        break;
    }
    }
    zero = 0;
    temp = 0x1000 | *(u16 *)(obj + 2);
    *(u16 *)(obj + 2) = temp;
    *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 0x19) = zero;
    tbl = (u32 *)0x08671BB0;
    p18 = obj + 0x18;
    invokeScriptStep(p18, obj + 0x22, *tbl);
    *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 0x19) += 1;
    p18 += *(s16 *)(obj + 0x22) * 2;
    sub_080C31E0(obj, ((u32 *)*(u32 *)(obj + 0x14))[*(u8 *)p18]);
}



