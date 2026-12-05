extern void setObjectAnimation(void *, void *, s32, s32);
extern void sub_08005E80(s32);
extern void setPartsPeriodicSignalFlag(s32);
extern void *sub_0809C598(void *, s32, s32, s32);
extern void startScriptStep(void *, void *, void *);
extern void *gScriptCmdCallbackTable;
extern u32 nextRandomWord(void);

/* Handle a scripted entity action: advance its base position, fire a periodic signal at random, run collision probes at state 0x3C, then reset animation and dispatch the script step. */ void handleScriptedEntityAction(void *actor)
{
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *anim = work + 0x34;
    u8 *state = work + 0x48;
    u32 rnd;
    s32 base;
    s32 delta;
    void *a;
    void *b;
    void **handlerTable;

    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) <= 0x13) return;
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) & 2) {
        base = *(s32 *)(work + 8);
        delta = 0x10000;
    } else {
        base = *(s32 *)((u8 *)work + 8);
        delta = -0x10000;
    }
    *(s32 *)(work + 8) = base + delta;
    rnd = nextRandomWord();
    if ((rnd & 0x3f) == 0) {
        setPartsPeriodicSignalFlag(*(s32 *)(state + 8));
    }
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) != 0x3C) return;
    a = sub_0809C598(self, *(s32 *)(work + 8), *(s32 *)(work + 0xC) - 0x200000, 1);
    b = sub_0809C598(self, *(s32 *)(work + 8), *(s32 *)(work + 0xC) - 0x200000, -1);
    if (a == 0 && b == 0) {
        *(u8 *)(self + 0x4C) = 1;
    } else {
        sub_08005E80(0x168);
    }
    setObjectAnimation(sprite, anim, 9, 0);
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    handlerTable = &gScriptCmdCallbackTable;
    startScriptStep(self + 0x18, self + 0x22, *handlerTable);
}
