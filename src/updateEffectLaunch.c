extern void sub_080BE5A4(void);
extern void setFadeLevel(s32, s32);
extern s32 getAngleFromDelta(s32, s32);
extern s32 nextRandomWord(void);
extern s32 fixedPointDistance(s32, s32);
extern void setObjectModeWord(s32, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Computes launch angle and distance for an effect and dispatches its script. */ void updateEffectLaunch(u8 *entity) {
    u8 *sprite = *(u8 **)(entity + 0x3c);
    u8 *state = sprite + 0x48;
    s32 *scriptTable;
    s32 a;
    s32 b;
    s32 v;
s32 __repair_phase_v;

    sub_080BE5A4();
    v = *(s32 *)(state + 0x40) + 0x800;
    *(s32 *)(state + 0x40) = v;
    if (v > 0x10000) *(s32 *)(state + 0x40) = 0x10000;
    setFadeLevel(*(s32 *)(state + 0x34), *(s32 *)(state + 0x40));
    if (*(s32 *)(state + 0x40) != 0x10000) return;

    a = *(s32 *)(sprite + 8) + 0xFF000000;
    b = *(s32 *)(sprite + 0xc) + 0xFEB00000;
    *(s32 *)(state + 0x70) = getAngleFromDelta(b, a) & 0xFFFF;
    *(s32 *)(state + 0x74) = 0;
    if (nextRandomWord() & 1) {
        *(s32 *)(state + 0x78) = 4;
    } else {
        *(s32 *)(state + 0x78) = -4;
    }
    __repair_phase_v = fixedPointDistance(a, b);
    *(s32 *)(state + 0x7c) = __repair_phase_v;
    if (__repair_phase_v > 0x680000) goto wrap;
    if (__repair_phase_v > 0x002FFFFF) goto wrap;
    *(s32 *)(state + 0x80) = 0x8000;
    goto done;
wrap:
    *(s32 *)(state + 0x80) = 0xFFFF8000;
done:
    setObjectModeWord(*(s32 *)(state + 0x1c), 2);
    *(u8 *)(entity + *(s16 *)(entity + 0x22) * 2 + 0x19) = 0;
    scriptTable = (s32 *)0x08671BB0;
    invokeScriptStep(entity + 0x18, entity + 0x22, *scriptTable);
}
