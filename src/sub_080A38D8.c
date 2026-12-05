extern u8 gMainWorkspace[];
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, s32);

void sub_080A38D8(void *arg0)
{
    u8 *actor = (u8 *)arg0;
    u8 *work = *(u8 **)(actor + 0x3C);
    s32 *slot = (s32 *)(work + 0x48);
    u8 *base = gMainWorkspace;
    s32 value = *(s32 *)(base + 0x174C);
    u8 *script;

    if (value <= 0xFFFFFF) slot[14] = 0; else slot[14] = 1;

    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
    {
        s32 *ext = (s32 *)0x08671BB0;
        script = actor + 0x18;
        startScriptStep(script, actor + 0x22, *ext);
    }
    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) += 1;
    script += (*(s16 *)(actor + 0x22)) * 2;
    sub_080C31E0(actor, *(void **)(*(u32 *)(actor + 0x14) + *script * 4));
}
