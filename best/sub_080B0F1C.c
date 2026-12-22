extern s32 applyDirectionNudge(void *b, void *c);
extern s32 sub_080B318C(void *o);
extern void sub_080B317C(void *o);
extern void sub_080B2FFC(void *o);
extern void advanceMotion(void *b, s32 v);
extern void invokeScriptStep(void *ctx, void *idx, u32 fn);
extern void _call_via_r1(void *o, void *fn);
extern u32 gScriptCallbackTable;

void sub_080B0F1C(u8 *o)
{
    u8 *b;
    u8 *c;
    u8 *p;
    s32 v;
    void *handler;
    s32 zero;

    b = *(u8 **)(o + 0x3C);
    p = b + 0x48;
    c = *(u8 **)(o + 0x4C);
    applyDirectionNudge(b, c);
    if ((u32)(*(u32 *)(b + 8) + 0xFF5FFFFF) > 0x00BFFFFE) {
        goto l1;
    }
    if (sub_080B318C(o) != 0) {
        sub_080B317C(o);
    }
l1:
    { u32 t; t = *(u8 *)(p + 5) + 1; zero = 0; *(u8 *)(p + 5) = t; }
    if ((u8)*(u8 *)(p + 5) == 100) {
        *(u8 *)(p + 5) = zero;
        sub_080B2FFC(o);
    }
    *(u32 *)(b + 0x10) = (s32)*(s8 *)(c + 0x35) << 15;
    v = *(s32 *)(b + 0x0C);
    if (v > (188 << 17)) {
        *(u32 *)(b + 0x14) = 0xFFFFC000;
    } else if (v <= 0x016FFFFF) {
        *(u32 *)(b + 0x14) = 128 << 7;
    } else {
        *(u32 *)(b + 0x14) = zero;
    }
    advanceMotion(b, 0);
    if (*(s8 *)(c + 0x35) == -1 && *(s32 *)(b + 8) <= 0x005FFFFF) {
        *(u8 *)(c + 0x35) = 1;
        *(u8 *)(p + 7) += 1;
    } else if ((*(volatile u8 *)(c + 0x35), *(s8 *)(c + 0x35) == 1) && *(s32 *)(b + 8) > 0x01A00000) {
        *(u8 *)(c + 0x35) = 0xFF;
        *(u8 *)(p + 7) += 1;
    }
    if (*(u8 *)(p + 7) == 1) {
        s16 stepIndex;
        u8 *stepTable;
        u32 *scriptFn;
        stepIndex = *(s16 *)(o + 0x22);
        *(u8 *)(o + stepIndex * 2 + 0x19) = 0;
        scriptFn = &gScriptCallbackTable;
        stepTable = o + 0x18;
        invokeScriptStep(stepTable, o + 0x22, *scriptFn);
        stepIndex = *(s16 *)(o + 0x22);
        *(u8 *)(o + stepIndex * 2 + 0x19) += 1;
        stepIndex = *(s16 *)(o + 0x22);
        stepTable += stepIndex * 2;
        handler = ((void **)*(u32 *)(o + 0x14))[*(u8 *)stepTable];
        _call_via_r1(o, handler);
    }
}
