extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void spawnScaledEffect(void *, s32);
extern void stepDelayTimer(void *, void *);
extern void playSound(s32);
extern void *spawnEntity(s32, s32, s32, s32);
extern void _call_via_r1(void *, void *);

struct S_02025FF0_830E0 {
    u8 _00[0x10];
    u32 field10;
    u8 _14[0x14ED - 0x14];
    u8 field14ED;
    u8 _14EE[0x1720 - 0x14EE];
    u32 field1720;
    u8 _1724[0x173A - 0x1724];
    u8 field173A;
    u8 _173B[0x18C2 - 0x173B];
    u16 field18C2;
};
extern struct S_02025FF0_830E0 gMainWorkspace;

void updateAreaSpecialAction(void *arg0)
{
    u8 *r6 = (u8 *)arg0;
    u8 *r8 = *(u8 **)(r6 + 0x6C) + 4;
    u8 *r5 = *(u8 **)(r6 + 0x38);
    u8 *r4 = r8;

    if (applyAreaSpecialBehavior(r6, r5, r4) > 0) {
        _call_via_r1(r6, *(void **)(r6 + 0x24));
        return;
    }
    *(s32 *)(r4 + 0x10) -= 1;
    *(s32 *)(r5 + 0x14) += 0x8000;
    *(s32 *)(r5 + 0x18) += 0xFFFF0000;

    if (!(*(s32 *)(r4 + 0x10) & 0xF)) {
        spawnScaledEffect((void *)gMainWorkspace.field1720, 1);
    }

    if (!(*(s32 *)(r4 + 0x10) & 7) && *(s32 *)(r4 + 0x10) > 0x20) {
        void *t = spawnEntity(*(s32 *)(r6 + 0x28), 0x75, 0xA, 0x12);
        if (t != NULL) {
            *(s32 *)((u8 *)t + 0x9C) = *(s32 *)(r4 + 0x10) >> 3;
        }
    }

    if (*(s32 *)(r4 + 0x10) == 0) {
        _call_via_r1(r6, *(void **)(r6 + 0x24));
        return;
    }

    *(u16 *)(r5 + 0) = gMainWorkspace.field18C2;
    stepDelayTimer(r8 + 0x1C, r5);

    *(s32 *)(r4 + 0x14) -= 1;
    if (*(s32 *)(r4 + 0x14) == 0) {
        playSound(0xB0 << 1);
        *(s32 *)(r4 + 0x14) = 0x14;
    }

    if (gMainWorkspace.field173A == 0x1C ||
        (gMainWorkspace.field14ED == 0 && gMainWorkspace.field10 != 0)) {
        _call_via_r1(r6, *(void **)(r6 + 0x24));
    }
}
