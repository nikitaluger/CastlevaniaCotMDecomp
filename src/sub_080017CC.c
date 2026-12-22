void invokeScriptStep(void *, void *, void *);

void sub_080017CC(u8 *a0)
{
    void **handlerTable;
    u8 *p = a0 + (*(s16 *)(a0 + 0x22)) * 2;
    if ((a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] == 3) {
        (a0 + (*(s16 *)(a0 + 0x22)) * 2)[0x19] = 0;
        handlerTable = (void **)0x08671BB0;
        invokeScriptStep(a0 + 0x18, a0 + 0x22, *handlerTable);
    }
}
