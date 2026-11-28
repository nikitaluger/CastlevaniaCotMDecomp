extern s32 checkGlobalStateChange(void *, void *, void *);
extern void advanceRoomScroll(void *, s32);
extern void setSpriteScreenPosition(void *, void *);
extern void setDirectionVector(void *, u32);
extern void *sub_08016A2C(s32, void *, void *);
extern void playSound(s32);
extern void *gMainObjTimerCallbacks;
extern void *gScriptStepCallbacks;

struct GameWorkspace {
    u8 _0[0x1510];
    u8 f1510;
    u8 _1[0x1728 - 0x1511];
    s32 f1728;
    s32 f172C;
    u8 _2[0x173A - 0x1730];
    u8 f173A;
    u8 _3[0x1744 - 0x173B];
    s32 f1744;
    s32 f1748;
};
extern struct GameWorkspace gMainWorkspace;

void sub_0806ED1C(void *arg0)
{
    u8 *a = (u8 *)arg0;
    u8 *work = *(u8 **)(a + 0x6C) + 4;
    u8 *sprite = *(u8 **)(a + 0x38);
    s32 status;
    s32 flag;
    s32 idx;
    s32 idx_a;
    s32 idx_b;
    s32 zero;
    u8 *extra;
    u8 *result;

    status = checkGlobalStateChange(a, sprite, work);
    if (status != 0)
        return;

    if (--*(s32 *)(work + 0x10) != 0)
        return;

    if ((u8)(gMainWorkspace.f173A - 0x10) > 1) {
        ((void (*)(void *))*(void **)(a + 0x24))(a);
        return;
    }

    advanceRoomScroll(a, 0);

    if (*(u16 *)(a + 0x84) == 2)
        *(s32 *)work = gMainWorkspace.f1744;
    else
        *(s32 *)work = gMainWorkspace.f1728;

    if (*(u16 *)(a + 0x84) == 2)
        *(s32 *)(work + 4) = *(s32 *)(gMainWorkspace.f1748 - 0x140000);
    else
        *(s32 *)(work + 4) = *(s32 *)(gMainWorkspace.f172C - 0x140000);

    setSpriteScreenPosition(sprite, work);
    sprite[0x2A] |= 0x40;
    *(s32 *)(sprite + 0x24) = 0x084729A4;
    *(s32 *)(work + 0x1C) = 0x80000;

    flag = *(u16 *)(a + 0x84);
    status = (flag == 1) ? 0xE0 : 0;
    *(u8 *)(work + 0x20) = status;
    if (*(u16 *)(*(u8 **)(*(u8 **)(a + 0x28) + 0x38) + 2) & 0x10)
        *(u8 *)(work + 0x20) = (status == 0) ? 0x80 : 0xA0;

    *(u8 *)(work + 0x21) = 0;
    *(s32 *)(work + 0x10) = 0;
    idx = *(u8 *)(work + 0x20);
    setDirectionVector(work, idx);

    zero = 0;
    *(u16 *)(sprite + 4) = 0x100;
    *(u16 *)(sprite + 6) = 0x100;
    *(u16 *)(sprite + 8) = (0x100 - *(u8 *)(work + 0x20)) << 8;

    extra = *(u8 **)(work + 0x3C);
    idx = gMainWorkspace.f1510 & 5;
    extra[1] = idx;
    result = (u8 *)sub_08016A2C(idx, &gMainWorkspace.f1510, extra);
    if (result == NULL) {
        idx_a = *(s16 *)(work + 0x22);
        *(u8 *)(a + idx_a * 2 + 0x19) = zero;
        ((void (*)(void *, void *, s32))*((void **)gScriptStepCallbacks))(a + 0x18, a + 0x22, 7);
    } else {
        *(s32 *)(work + 0x24) = 0x100;
        *(s32 *)(work + 0x40) = (s32)result;
        *(u8 *)(work + 0x44) = *(u8 *)(result + 1);
        idx_b = *(s16 *)(work + 0x22);
        *(u8 *)(a + idx_b * 2 + 0x19) = zero;
        ((void (*)(void *, void *))*((void **)gMainObjTimerCallbacks))(a + 0x18, a + 0x22);
    }
    playSound(0x8F);
}
