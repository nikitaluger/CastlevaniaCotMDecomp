extern s32 sub_080A02AC(void);
extern void *gScriptStepCallbacks;
extern void sub_080C31E8(void *, void *, s32, void *);
extern void sub_080C31E0(void *, void *);
extern u32 nextRandomWord(void);

void sub_0809D598(u8 *self)
{
    s32 mode;
    u8 *ai;
    s32 x;
    s32 y;
    s16 slot;
    
    u8 *step_1;
    u8 *step_3;
    u8 *step_2;
    u8 command;
    void *handler;
    void *handler_1;
    void **scriptFn;
    u8 *table;
    u32 rnd;
    u8 *temp;
    s32 temp2;

    mode = 0;
    handler = *(u8 **)(self + 0x3c); ai=(u8 *)handler;
    
    if (sub_080A02AC() == 0) {
        mode = 1;
    }

    x = *(s32 *)(ai + 8);
    temp2 = *(s32 *)(ai + 0xC);
    y = temp2;
    y += (s32)0xFFDE0000;
    x += (s32)0xFFBFFFFF;
    if ((u32)x > 0x017FFFFEu) goto dispatch;
    if (y <= 0xE00000) goto dispatch;
    if (y > 0x015FFFFF) goto dispatch;
    mode |= 2;

dispatch:
    switch ((u32)mode)
    {
    case 0:
        slot = *(s16 *)(self + 0x22);
        do { ai = self + slot * 2; } while (0);
        *(u8 *)(ai + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        table = self + 0x18;
        sub_080C31E8(table, self + 0x22, 2, *scriptFn);
        goto common;
    case 2:
        slot = *(s16 *)(self + 0x22);
        step_2 = self + slot * 2;
        *(u8 *)(step_2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        table = self + 0x18;
        sub_080C31E8(table, self + 0x22, 8, *scriptFn);
        goto common;
    case 3:
        rnd = nextRandomWord() & 1;
        if (rnd != 0) goto arg5;
        slot = *(s16 *)(self + 0x22);
        step_3 = self + slot * 2;
        *(u8 *)(step_3 + 0x19) = rnd;
        scriptFn = &gScriptStepCallbacks;
        table = self + 0x18;
        sub_080C31E8(table, self + 0x22, 5, *scriptFn);
        slot = *(s16 *)(self + 0x22);
        *(u8 *)(self + slot * 2 + 0x19) += 1;
        slot = *(s16 *)(self + 0x22);
        table = (self + slot * 2) + 0x18;
        command = *table;
        handler_1 = *(void **)(*(u32 *)(self + 0x14) + command * 4);
        sub_080C31E0(self, handler_1);
        return;
    case 1:
    arg5:
        slot = *(s16 *)(self + 0x22);
        step_1 = self + slot * 2;
        *(u8 *)(step_1 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        table = self + 0x18;
        sub_080C31E8(table, self + 0x22, 5, *scriptFn);
        goto common;
    }
common:
    slot = *(s16 *)(self + 0x22);
    *(u8 *)(self + slot * 2 + 0x19) += 1;
    slot = *(s16 *)(self + 0x22);
    table = self + 0x18 + slot * 2;
    command = *table;
    handler = *(void **)(*(u32 *)(self + 0x14) + command * 4);
    sub_080C31E0(self, handler);
}
