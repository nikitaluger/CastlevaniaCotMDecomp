extern void setObjectAnimation(void *, void *, s32, s32);
extern void advanceAnimTrackByDelta(void *, void *, void *);
extern void sub_080A2DC8(void *);
extern void playSound(s32);
extern void SetWorkspaceFlagsByState(s32);
extern void invokeScriptStep(void *, void *, void *);
extern void _call_via_r1(void *, void *);
extern u32 gScriptCallbackTable;
extern u32 D_0866FDEC[];

#define STATE ((u8)(*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19)))
#define STEP (*(s16 *)(stepArg + 0xE))

void sub_080A1434(u8 *self) {
  s32 sentinel_const0 = 14;
    u8 *state;
    u8 *sprite;
    u8 *stepArg;
    u8 *ctrl;
    u32 **slot;

    sprite = *(u8 **)(self + 0x38);
    state = *(u8 **)(self + 0x3C);
    do { do { do { stepArg = state + 0x34; } while (0); } while (0); } while (0);
    do { do { do { ctrl = state + 0x48; } while (0); } while (0); } while (0);

    if (!(2U & (STATE))) {
        *(u16 *)sprite = (*(u16 *)sprite & 0xFFF) | 0xE000;
    }
    if (STEP == sentinel_const0 || STEP == 0x18) {
        advanceAnimTrackByDelta(sprite, stepArg, (void *)D_0866FDEC[ctrl[0x16]]);
        if (!(stepArg[0] & 2U))
            return;
        if (STEP == sentinel_const0) {
            *(u32 *)(state + 8) += (*(u16 *)(sprite + 2) & 0x10) ? 0x120000 : -0x120000;
        }
        if (STEP == 0x18) {
            *(u32 *)(state + 8) += (*(u16 *)(sprite + 2) & 0x10) ? 0x260000 : -0x260000;
        }
    }
    setObjectAnimation(sprite, stepArg, 0, 0);
    sub_080A2DC8(self);
    if (*(u32 **)(ctrl + 4) != 0) {
        u32 *p;
        p = *(u32 **)(ctrl + 4);
        _call_via_r1(p, (void *)p[0x24 / 4]);
    }
    if (*(u32 **)(ctrl + 8) != 0) {
        u32 *p;
        p = *(u32 **)(ctrl + 8);
        _call_via_r1(p, (void *)p[0x24 / 4]);
    }
    playSound(0xC3 << 1);
    SetWorkspaceFlagsByState(0xD);
    STATE = 0;
    slot = &gScriptCallbackTable;
    invokeScriptStep(self + 0x18, self + 0x22, (void *)*slot);
    STATE++;
    _call_via_r1(self, (void *)*(u32 **)((u8 *)(*(u32 ***)(self + 0x14))[*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 2)]));
}
