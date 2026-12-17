extern void *allocSpriteObject(void);
extern void _call_via_r1(u8 *, void *);
extern void _call_via_r3(u8 *, u8 *, s32, u32);
extern u32 gScriptStepCallbacks;

void sub_0800F7CC(u8 *self)
{
    u8 *sprite;
    void *handler;
    s32 zero;

    sprite = allocSpriteObject();
    if (sprite == NULL) {
        handler = *(void **)(self + 0x24);
        _call_via_r1(self, handler);
        return;
    }
    *(u8 **)(self + 0x38) = sprite;
    *(u8 *)(self + 0x40) = (zero = 0);
    *(u8 *)(sprite + 0x2a) &= 0xbf;
    *(u32 *)(sprite + 0x14) = zero;
    *(u32 *)(sprite + 0x18) = zero;

    switch (*(s8 *)(self + 0x3c)) {
    case 0: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 1, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 1: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 2, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 2: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 3, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 3: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 4, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 4: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 5, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 5: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 6, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 6: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 7, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 7: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 8, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    case 8: {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptStepCallbacks;
        stepTable = self + 0x18;
        _call_via_r3(stepTable, self + 0x22, 9, *scriptFn);
        stepIndex = *(s16 *)(self + 0x22);
        *(u8 *)(self + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(self + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(self + 0x14))[*(u8 *)stepTable];
        _call_via_r1(self, handler);
        return;
    }
    default:
        return;
    }
}
