extern void resolveHorizontalMove(void *);
extern void startScriptStep(void *, void *, u32);
extern void stepDelayTimer(void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern u32 gScriptCmdCallbackTable[];

void sub_08089030(void *arg0)
{
    u32 *new_var;
    u8 *self = (u8 *)arg0;
    u8 *actor = *(u8 **)(self + 0x6C);
    u8 *motion = actor + 4;
    u8 *view = *(u8 **)(self + 0x38);

    resolveHorizontalMove(motion);
    if (*(s32 *)(actor + 4) > 0xDFFFFF) {
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        new_var = gScriptCmdCallbackTable;
        startScriptStep(self + 0x18, self + 0x22, new_var[0]);
    } else {
        do { stepDelayTimer(actor + 0x20, view); } while (0);
        setSpriteScreenPosition(view, motion);
    }
}
