extern s32 checkGlobalStateChange(void *, void *, void *);
extern void sub_080C31E0(void *, void *);
extern void advanceRoomScroll(void *, s32);
extern void setSpriteScreenPosition(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern void sub_080C31E4(void *, void *, s32);
extern u8 gMainWorkspace[];
extern s32 gMainObjTimerCallbacks;

void sub_0806FB2C(void *arg0)
{
    u8 *self = arg0;
    u8 *base;
    u8 *object = *(u8 **)(self + 0x6C) + 4;
    u8 *parent = *(u8 **)(self + 0x38);
    u8 *objectData = object;
    u16 *modePtr;
    u16 mode;
    s32 v;
    u8 *dst;

    if (checkGlobalStateChange(self, parent, objectData) != 0)
        return;
    if ((*(s32 *)(objectData + 0x10) -= 1) != 0)
        return;

    if ((u8)(*(u8 *)(base + 0x173A) - 0x10) > 1) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }
    advanceRoomScroll(self, 3);

    modePtr = (u16 *)(self + 0x84);
    mode = *modePtr;
    if (mode == 2)
        *(s32 *)(objectData + 0) = *(s32 *)(base + 0x1744);
    else
        *(s32 *)(objectData + 0) = *(s32 *)(base + 0x1728);
    if (mode == 2)
        v = *(s32 *)(base + 0x1748);
    else
        v = *(s32 *)(base + 0x172C);
    *(s32 *)(objectData + 4) = v + (s32)0xFFEC0000;

    setSpriteScreenPosition(parent, objectData);
    startEffectTimer(object + 0x2C, 0, (void *)0x08472A3C);

    {
        u8 *other = *(u8 **)(self + 0x28);
        u16 otherFlags = *(u16 *)(*(u8 **)(other + 0x38) + 2);
        if ((otherFlags & 0x10) != 0)
            *(u16 *)(parent + 2) |= 0x10;
        else
            *(u16 *)(parent + 2) &= 0xFFEF;
    }

    dst = *(u8 **)(object + 0x3C);
    dst[1] = *(u8 *)(base + 0x1510) & 5;

    if (mode == 1) {
        v = (s32)0xFFFD0000;
        if ((*(u16 *)(parent + 2) & 0x10) != 0)
            v = 0x30000;
    } else {
        v = 0x30000;
        if ((*(u16 *)(parent + 2) & 0x10) != 0)
            v = (s32)0xFFFD0000;
    }
    *(s32 *)(objectData + 8) = v;
    *(s32 *)(object + 0x48) = -(v / 64);
    *(s32 *)(objectData + 0x10) = 0x20;
    *(s32 *)(objectData + 0x14) = 1;

    {
        u8 *p = self + 0x22 + *(s16 *)(self + 0x22) * 2;
        *(u8 *)(p + 0x19) = 0;
    }
    { const s32 *gMainObjTimerCallbacks_ptr = &gMainObjTimerCallbacks; sub_080C31E4(self + 0x18, self + 0x22, *gMainObjTimerCallbacks_ptr); }
}
