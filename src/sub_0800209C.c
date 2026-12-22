extern u16 D_03000830[];
extern u32 D_08671BB0[];

void invokeScriptStep(void *, void *, void *);

void sub_0800209C(u8 *a0)
{
    void **handlerTable;
    u32 n;
    u8 *ctx;
    s32 off;

    n = D_03000830[4] + 0x0D;
    D_03000830[4] = n;
    if ((u16)n > 15) {
        (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] = 0;
        handlerTable = (void **)D_08671BB0;
        ctx = a0 + 0x18;
        invokeScriptStep(ctx, a0 + 0x22, *handlerTable);
        (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] = (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] + 1;
        off = *(u8 *)(ctx + ((*(s16 *)(a0 + 0x22)) << 1));
        ((void (*)(u8 *))(((u32 *)*(u32 *)(a0 + 0x14))[off]))(a0);
    }
}
