extern void setObjectAnimation(s32, void *, s32, s32);
extern void setEffectBehavior(s32, s32);
extern void invokeScriptStep(void *, void *, s32);

void sub_08099BF8(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *sprite = *((u8 **)(self + 0x38));
    u8 *work = *((u8 **)(self + 0x3C));
    u8 *animState = work + 0x34;
    u8 *parts = work + 0x48;
    s32 *scriptCb;
    u16 zeroByte = 0;
    s32 zeroWord = 0;
    {
        struct SpriteAttrs { u8 pad[2]; u16 flags; } *attrs = (struct SpriteAttrs *)sprite;
        if (*(s32 *)(work + 8) <= 0xFFFFFF)
            attrs->flags |= 0x10;
        else
            attrs->flags &= 0xFFEF;
    }
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) != 10)
        return;
    { u16 tmp = *(u16 *)(work + 4) & 0xFFFB; zeroWord = 0; zeroByte = zeroWord; *(u16 *)(work + 4) = tmp; *(s32 *)(work + 0x10) = zeroWord; }
    *(s32 *)(work + 0x14) = (s32)0xFFFB0000;
    setObjectAnimation((s32)sprite, animState, 0x26, 0);
    setEffectBehavior(*(s32 *)(parts + 8), 1);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = zeroByte;
    scriptCb = (s32 *)0x08671BB0;
    invokeScriptStep(self + 0x18, self + 0x22, *scriptCb);
}
