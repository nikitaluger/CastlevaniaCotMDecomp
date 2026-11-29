void advanceMotion(void *, s32);
void sub_080C31E0(void *, void *);

void sub_080A2B00(void *arg0) {
    u8 *sprite = *(u8 **)((u8 *)arg0 + 0x38);
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    s32 scriptOff;
    u8 *cmdArray;
u8 *__repair_phase_cmdArray;
    s32 *table;

    scriptOff = *(s16 *)((u8 *)arg0 + 0x22) * 2;
    if (*(u8 *)((u32)scriptOff + (u32)arg0 + 0x19) & 2) {
        { u16 v = *(u16 *)sprite & 0x0fff; s32 mask = (s32)0xFFFFC000; *(u16 *)sprite = v | mask; }
    }
    table = (s32 *)0x08101AC4;
    advanceMotion(work, table[*(u8 *)((u8 *)arg0 + 0x50)]);
    scriptOff = *(s16 *)((u8 *)arg0 + 0x22) * 2;
    if (*(u8 *)((u32)scriptOff + (u32)arg0 + 0x19) == 0x1e) {
        *(u8 *)(*(u8 **)(work + 0x28) + 1) = 0;
    }
    scriptOff = *(s16 *)((u8 *)arg0 + 0x22) * 2;
    if ((*(u8 *)((u32)scriptOff + (u32)arg0 + 0x19)) > 0x1e && ((*(u8 *)((u32)scriptOff + (u32)arg0 + 0x19)) & 1)) {
        cmdArray = sprite;
        cmdArray += 0x2a;
        *(u8 *)cmdArray &= 0xbf;
    } else {
        __repair_phase_cmdArray = sprite;
        __repair_phase_cmdArray += 0x2a;
        *(u8 *)__repair_phase_cmdArray |= 0x40;
    }
    if (*(u8 *)((*(s16 *)((u8 *)arg0 + 0x22) * 2) + (u32)arg0 + 0x19) == 0x3c) {
        sub_080C31E0(arg0, *(void **)((u8 *)arg0 + 0x24));
    }
}
