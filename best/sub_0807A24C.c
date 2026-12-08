s32 stepDelayTimer(void *arg0, s32 arg1);
void playSound(u16 songId);
void sub_080168C4(void);
void *sub_080168F8(void);
s32 sub_0806D518(void *arg0, void *arg1, void *arg2);
void sub_0806D588(void *arg0, void *arg1);
void sub_0806D330(void *arg0, void *arg1);
void sub_080C31E4(void *arg0, void *arg1, s32 arg2);
extern s32 gScriptCmdCallbackTable;

void sub_0807A24C(void *arg0)
{
    u8 *base;
    u8 *inner;
    u16 *field38;
    u8 *innerCopy;
    u8 *timer;
    u8 *ws;
    u8 *ws14;
    void *node;
    s32 value;
    s32 zero;

    base = *(u8 **)((u8 *)arg0 + 0x6C);
    inner = base + 4;
    field38 = *(u16 **)((u8 *)arg0 + 0x38);
    innerCopy = inner;
    if (sub_0806D518(arg0, field38, innerCopy) != 0)
        return;
    value = *(s32 *)(innerCopy + 0x0C) + 0x4000;
    *(s32 *)(innerCopy + 0x0C) = value;
    if (value > 0x80000)
        *(s32 *)(innerCopy + 0x0C) = 0x80000;
    *(s32 *)(base + 4) = *(s32 *)(base + 4) + *(s32 *)(innerCopy + 8);
    *(s32 *)(innerCopy + 4) = *(s32 *)(innerCopy + 4) + *(s32 *)(innerCopy + 0x0C);
    value = *(s32 *)(innerCopy + 0x14) - 1;
    *(s32 *)(innerCopy + 0x14) = value;
    if (value == 0) {
        playSound(0x14C);
        *(s32 *)(innerCopy + 0x14) = 0x1E;
    }
    sub_080168C4();
    timer = base + 0x20;
    for (node = sub_080168F8(); node != NULL; node = sub_080168F8()) {
        if (*(s32 *)((u8 *)node + 8) == *(s32 *)(inner + 0x2C)) {
            *(void **)(inner + 0x4C) = node;
            { u8 nodeByte = *(u8 *)((u8 *)node + 1); *(u8 *)(inner + 0x50) = nodeByte; }
            zero = 0;
            *(s16 *)(*(u8 **)(inner + 0x2C) + 0x16) = 5;
            *(s32 *)(innerCopy + 0x10) = 0x12C;
            *(s32 *)(innerCopy + 0x14) = 1;
            *(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) = (u8)zero;
            sub_080C31E4((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, gScriptCmdCallbackTable);
            break;
        }
    }
    ws = (u8 *)0x02025FF0;
    *field38 = *(u16 *)(ws + 0x18C2);
    stepDelayTimer(timer, (s32)field38);
    sub_0806D588(field38, innerCopy);
    ws14 = ws + 0x14ED;
    if (*(u8 *)(ws + 0x173A) == 0x1C ||
        (*ws14 == 0 && *(s32 *)(ws + 0x10) != 0)) {
        ((void (*)(void *))(*(void **)((u8 *)arg0 + 0x24)))(arg0);
        return;
    }
    sub_0806D330(arg0, field38);
}
