extern void sub_08011368(void *a, void *q, s32 n, s32 m);
extern s32 sub_08014964(s32 v);
extern s32 isObjectInView(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sub_08014900(s32 v);
extern s32 sub_08005820(s32 v);
extern void invokeScriptStep(void *a, void *b, s32 c);

void updateEntityScriptTimer(u8 *entity)
{
    u8 *dataA;
    u8 *dataB;
    u8 *posData;
    u8 *timerData;
    s32 *scriptCmd;
    s32 zeroVal;
    s32 val8;
    s32 valC;

    dataA = *(u8 **)(entity + 0x38);
    dataB = *(u8 **)(entity + 0x3C);
    posData = dataB + 0x34;
    timerData = dataB + 0x48;
    sub_08011368(dataA, posData, 0, 1);
    if (sub_08014964(*(s32 *)(dataB + 0x0C)) <= 0) {
        goto L;
    }
    val8 = *(s32 *)(dataB + 8);
    valC = *(s32 *)(dataB + 0x0C);
    zeroVal = 0;
    if (isObjectInView(val8, valC, 0, 0, zeroVal, 8) != 1) {
        goto L;
    }
    if (sub_08014900(*(s32 *)(dataB + 8)) > 0x002FFFFF) {
        goto L;
    }
    *(u8 *)(entity + 0x19 + (*(s16 *)(entity + 0x22) << 1)) = zeroVal;
    scriptCmd = (s32 *)0x08671BB0;
    invokeScriptStep(entity + 0x18, entity + 0x22, *scriptCmd);
    return;

L:
    *(u16 *)(timerData + 4) -= 1;
    if (*(s16 *)(timerData + 4) >= 0) {
        return;
    }
    *(u32 *)(dataB + 0x10) = (*(s32 *)(dataB + 8) > *(s32 *)(timerData)) ? 0xFFFFE000 : (128 << 6);
    *(u16 *)(timerData + 4) = sub_08005820(101) + 120;
}
