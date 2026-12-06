extern void sub_08011368(s32, void *, u16, u8);
extern s32 sub_08005820(void);
extern void *sub_0805FAEC(s32, s32);
extern void sub_080C31E4(void *, void *, s32);

void sub_08020AE8(u8 *self)
{
    s32 anim;
    u8 *work;
    u8 *state;
    u8 *g;
    void **slotPtr;
    void *entry;
    void *child;
    s32 i;
    s32 idx;
    s32 randomWord;
    s32 parity;
    u16 timer;
    s32 value;
    u32 slotOff;
    u32 tableOff;
    s16 tableA;
    s16 tableB;
    s32 scaled;
    u32 tableIndex;

    anim = *(s32 *)(self + 0x38);
    work = *(u8 **)(self + 0x3C);
    state = work + 0x48;
    sub_08011368(anim, work + 0x34, 5, 0);
    if (*(s16 *)(state + 0x1C) <= 0 && *(s16 *)(state + 8) <= 0) {
        slotPtr = (void **)(work + 0x58);
        for (i = 2; i >= 0; i--) {
            entry = *slotPtr;
            if (entry != 0) {
                *(u16 *)((u8 *)entry + 0x6C) = *(u16 *)((u8 *)entry + 0x6C) | 1;
                *slotPtr = 0;
            }
            slotPtr++;
        }
        *(u8 *)(self + (*(s16 *)(self + 0x22)) * 2 + 0x19) = 0;
        sub_080C31E4(self + 0x18, self + 0x22, *(s32 *)0x08671BB0);
        return;
    }

    g = (u8 *)0x02025FF0;
    randomWord = *(s32 *)(g + 0x189C);
    parity = ((randomWord + (s32)((u32)randomWord >> 0x1F)) >> 1) & 1;
    if (parity != 0) {
        *(s32 *)(work + 0x48) = 0x10000;
    } else {
        *(s32 *)(work + 0x48) = parity;
    }

    timer = *(u16 *)(state + 8) - 1;
    *(u16 *)(state + 8) = timer;
    if ((s32)(timer << 0x10) < 0) {
        idx = 3 - *(s16 *)(state + 0x1C);
        if (idx == 0) {
            *(s16 *)(state + 0x20) = (s16)sub_08005820();
            value = *(s32 *)(g + 0x174C);
            if (value < 0) {
                value += 0xFFFF;
            }
            *(s16 *)(state + 0x1E) = (s16)(value >> 0x10);
        }
        child = sub_0805FAEC(*(s32 *)(g + 0x1870), 0x9C);
        slotOff = idx * 4;
        *(void **)(state + 0x10 + slotOff) = child;
        if (child != 0) {
            tableOff = slotOff + (*(s16 *)(state + 0x20) * 0xC);
            tableA = *(s16 *)(0x080CE804 + tableOff);
            tableB = *(s16 *)(0x080CE806 + tableOff);
            scaled = ((s32)tableB << 0x10) + (s32)0xFFFF8000;
            tableIndex = (*(u8 *)(g + 0x18A8) + 1) << 6;
            scaled += *(s32 *)(0x02021E90 + 0x127C + tableIndex);
            if (scaled < 0) {
                scaled += 0xFFFF;
            }
            *(s16 *)((u8 *)child + 0x4C) = *(s16 *)(state + 0x1E) + tableA;
            *(s16 *)((u8 *)child + 0x54) = (s16)(scaled >> 0x10);
            *(void **)((u8 *)child + 0x5C) = self;
        }
        *(s16 *)(state + 8) = 8;
        timer = *(u16 *)(state + 0x1C) - 1;
        *(u16 *)(state + 0x1C) = timer;
        if ((s32)(timer << 0x10) == 0) {
            *(s16 *)(state + 8) = 0x10;
        }
    }
}
