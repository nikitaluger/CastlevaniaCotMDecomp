extern s32 _call_via_r1(u8 *, s32);
extern s32 _call_via_r0(u8 *);
extern s32 divideInt(s32, s32);
extern void invokeScriptStep(u8 *, u8 *, s32);
extern void sub_080C2F30(u8 *, u8 *, s32);

void sub_08002FD4(u8 *obj)
{
char *__repair_addr;

    u8 *st;
    u32 op;
    u8 *temp;

    __repair_addr = (char *)(obj + 0x22);
temp = obj + 0x18;
op = *(u8 *)(temp + (*(s16 *)(__repair_addr) * 2));

    _call_via_r1(obj, *(s32 *)((u8 *)obj - 0x04));
    _call_via_r0(obj);
    st = *(u8 **)(obj + 0x38);
    divideInt(*(s32 *)(st + 0x04), *(s32 *)(st + 0x08));
    invokeScriptStep(obj + 0x18, obj + 0x22, *(s32 *)0x08671BB0);
    sub_080C2F30(obj, st, *(s32 *)(st + 0x0C));
}
