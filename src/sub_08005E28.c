extern void sub_080C31E4(void *, void *, s32);
extern u8 D_080C98AF[];
extern struct S_03000830 { u8 pad[8]; u16 field8; } gCrossfadeGfxState;

void sub_08005E28(void *entity)
{
    u8 *self = (u8 *)entity;

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0x10) {
        gCrossfadeGfxState.field8 = 0x10;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            s32 *scriptArg = (s32 *)0x08671BB0;
            sub_080C31E4(self + 0x18, self + 0x22, *scriptArg);
        }
    } else {
        gCrossfadeGfxState.field8 = D_080C98AF[*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) - 1];
    }
}
