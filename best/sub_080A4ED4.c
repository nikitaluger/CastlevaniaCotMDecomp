extern void startScriptStep(void *, void *, s32);

void sub_080A4ED4(u8 *self)
{
    u8 *work = *(u8 **)(self + 0x3C);

    *(u16 *)(self + 0x7C) = 0x4000;

    if (*(s32 *)(work + 8) <= (s32)0xFF00FFFF)
        *(u16 *)(self + 0x84) = 0xFF20;
    else
        *(u16 *)(self + 0x84) = 0xE0;

    *(u32 *)(self + 0x6C) = 0;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    {
        s32 *scriptArg = (s32 *)0x08671BB0;
        startScriptStep(self + 0x18, self + 0x22, *scriptArg);
    }
}
