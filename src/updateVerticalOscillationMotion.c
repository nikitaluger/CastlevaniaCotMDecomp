extern void sub_08011368(void *a, void *q, s32 n, s32 m);
extern s32 sub_08014990(void *a);
extern void invokeScriptStep(void *a, void *b, s32 c);

/**
 * Updates vertical oscillation motion for an entity: advances animation, then increases or decreases
 * vertical velocity toward position bounds, or clears the script step and dispatches the next script
 * command when the motion reaches its limit.
 */
void updateVerticalOscillationMotion(u8 *o)
{
    u8 *a;
    u8 *b;
    u8 *p;
    u8 *q;
    s32 t;

    s32 fn;
    s32 *tp;

    a = *(u8 **)(o + 0x38);
    b = *(u8 **)(o + 0x3C);
    q = b + 0x34;
    p = b + 0x48;
    sub_08011368(a, q, 0, 1);
    if (sub_08014990(a) < 0) {
        t = *(s32 *)(b + 0x48); t -= *(s32 *)(p + 4);
        if (*(s32 *)(b + 8) < t) {
            goto clear;
        }
        *(u32 *)(b + 0x10) += 0xFFFFE800;
        if ((s32) * (u32 *)(b + 0x10) < (s32)0xFFFD8000) {
            *(u32 *)(b + 0x10) = 0xFFFD8000;
        }
        return;
    }
    if (*(s32 *)(b + 8) <= *(s32 *)(b + 0x48) + *(s32 *)(p + 4)) {
        goto grow;
    }

clear:
    *(u8 *)(o + 0x19 + (*(s16 *)(o + 0x22) << 1)) = 0;
    tp = (s32 *)0x08671BB0;
    invokeScriptStep(o + 0x18, o + 0x22, *tp);
    return;

grow:
    *(u32 *)(b + 0x10) += 192 << 5;
    if ((s32) * (u32 *)(b + 0x10) > (s32)(160 << 10)) {
        *(u32 *)(b + 0x10) = 160 << 10;
    }
}
