extern void sub_080008A0(void *dst, u32 value, u32 len);
extern s32 isGameStatusFlagSet(u32 flag);
extern void sub_08000900(u8 *src, u8 *dst, u32 size);
extern void decompressToVram(u32 *src, void *dst);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, void *);

extern u16 D_020279F0[];
extern u16 D_020226EC[];
extern u32 D_020279E8[];
extern u32 D_040000D4[];
extern u8 D_06014000[];
extern u32 D_06017C80[];
extern u32 D_06017C00[];
extern u8 *D_080CDAA8[];
extern u8 D_08100264[];
extern u32 D_050002C0[];
extern u8 D_06013800[];
extern u8 D_0862ED5C[];
extern u8 D_0865E2D4[];
extern u8 gSpriteKindTable[];
extern u16 gGfxIdIndexTable[];
extern u8 gSpriteGfxInfoTable[];
extern u32 gSpriteGfxTileBank[];

void sub_0805F31C(u8 *arg, u32 len) {
    u8 buf[0x90];
    u8 **base;
    u8 *obj;
    u32 flag;
    s32 sum;
    register s32 i;
    u32 off;
    s16 v;
    u16 val;
    u8 *entry;
    u8 *p;
    u8 *p_1;
    u8 *q;
    u16 a, b;
    u32 t;

    base = *(u8 ***)(arg + 0x3c);
    sub_080008A0(buf, 0x80, len);
    flag = 0;
    if (*(u16 *)(*base + 0x14) != 0) {
        s32 res = isGameStatusFlagSet(0);
        flag = (u32)(res | -res) >> 31;
    }
    i = 0;
    sum = buf + 0x80;
    *(u32 *)sum = (u32)(arg + 0x18);
    *(u32 *)(buf + 0x84) = (u32)(arg + 0x22);
    *(u32 *)(buf + 0x8c) = 0x06017C00;
    *(u32 *)(buf + 0x88) = (u32)D_06017C80;
    while (1) {
    sum = buf + 0x8c;
    off = flag << 3;
    obj = *base;
    p = obj + 4 + off;
    val = *(u16 *)p;
    v = *(s16 *)p;
    do { do { if (v < 0) {
        D_020279F0[i] = 0xFFFF;
        goto tail;
    } } while (0); } while (0);
    D_020279F0[i] = val;
    obj = *base;
    p = obj + 4 + off;
    v = *(s16 *)p;
    entry = (u8 *)((u8 *)D_080CDAA8 + ((u32)v << 4));
    if (*(u8 **)entry == 0) goto skipCopy;
    sub_08000900(*(u8 **)entry, buf + (i << 5), 0x20);
    sub_08000900(*(u8 **)entry, (u8 *)D_020226EC + (i << 5), 0x20);
    if (*(u8 **)(entry + 4) != 0)
        decompressToVram((u32 *)*(u8 **)(entry + 4), (void *)(D_06014000 + (i << 11)));
skipCopy:
    obj = *base;
    p = obj + 4 + off;
    v = *(s16 *)p;
    p = (u8 *)gSpriteKindTable + (u32)v * 5;
    a = *(u16 *)(p + 0xC);
    b = *(u16 *)(p + 0x10);
    p_1 = (u8 *)gGfxIdIndexTable + (u32)a * 4;
    t = (u32)*(u16 *)p_1 << 3;
    p = (u8 *)gSpriteGfxInfoTable + t;
    *(u32 *)buf = (u32)p;
    q = (u8 *)(u32)*(u16 *)((u8 *)D_040000D4 + (u32)b * 4);
    t = (u32)q << 3;
    q = (u8 *)gSpriteGfxInfoTable + t;
    t = (u32)gSpriteGfxTileBank + (((u32)gSpriteGfxInfoTable & 0xFFF) << 5);
    *(u32 *)D_040000D4 = t;
    *(u32 *)((u8 *)D_040000D4 + 4) = (u32)D_06017C00;
    *(u32 *)((u8 *)D_040000D4 + 8) = 0x80000040;
    (void)*(u32 *)((u8 *)D_040000D4 + 8);
    t = (u32)gSpriteGfxTileBank + (((u32)*(u16 *)(q + 4)) & 0xFFF) << 5;
    *(u32 *)D_040000D4 = t;
    *(u32 *)((u8 *)D_040000D4 + 4) = (u32)D_06017C80;
    *(u32 *)((u8 *)D_040000D4 + 8) = 0x80000040;
    (void)*(u32 *)((u8 *)D_040000D4 + 8);
tail:
    *(u32 *)sum = (u32)D_06017C00 + 0x100;
    *(u32 *)(buf + 0x88) = (u32)D_06017C80;
    off += 2;
    i++;
    if (i == 3) break;
    }
afterDma:
    *(u32 *)D_040000D4 = (u32)buf;
    *(u32 *)((u8 *)D_040000D4 + 4) = 0x05000300;
    *(u32 *)((u8 *)D_040000D4 + 8) = 0x80000040;
    (void)*(u32 *)((u8 *)D_040000D4 + 8);
    *(u32 *)D_040000D4 = (u32)D_0865E2D4;
    *(u32 *)((u8 *)D_040000D4 + 4) = 0x05000240;
    *(u32 *)((u8 *)D_040000D4 + 8) = 0x80000010;
    (void)*(u32 *)((u8 *)D_040000D4 + 8);
    v = *(s16 *)(*base + 0x16);
    if (v < 0) {
        *(u16 *)D_020279E8 = 0xFFFF;
        goto callbacks;
    }
    *(u16 *)D_020279E8 = (u16)v;
afterDma2:
    t = (u32)v * 12;
    p = (u8 *)D_020279E8 + t;
    if (*(u32 *)p != 0) {
        *(u32 *)D_020279E8 = *(u32 *)p;
        *(u32 *)((u8 *)D_020279E8 + 4) = (u32)D_08100264;
        *(u32 *)((u8 *)D_020279E8 + 8) = 0x80000010;
        (void)*(u32 *)((u8 *)D_020279E8 + 8);
    }
    if (*(u32 *)(p + 4) != 0)
        decompressToVram((u32 *)*(u32 *)(p + 4), (void *)D_050002C0);
    if ((s16)*(u16 *)D_020279E8 == 8)
        decompressToVram((u32 *)D_06013800, (void *)D_0862ED5C);
callbacks:
    i = *(s16 *)(arg + 0x22);
    *(u8 *)(arg + i * 2 + 0x19) = 0;
    invokeScriptStep(arg + 0x18, arg + 0x22, *(void **)D_06014000);
    *(u8 *)(arg + i * 2 + 0x19) = 1;
    {
        u32 b2 = *(u8 *)(arg + 0x18 + i * 2);
        sub_080C31E0(arg, *(void **)(*(u32 *)(arg + 0x14) + b2 * 4));
    }
}
