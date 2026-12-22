extern void sub_08011368(s32, void *, u16, u8);
extern s32 sub_08005820(void);
extern void *sub_0805FAEC(s32, s32);
extern void sub_080C31E4(void *, void *, s32);

typedef struct { u16 v; } Field_u16;
static inline short __repair_store_halfword(int x){x=(unsigned int)x<<16;x=(int)x>>16;return x;}

void sub_08020AE8(u8 *self)
{
int __repair_literal;

    s32 anim;
    u8 *work;
    u8 *state;
    u8 *g;
    void **slotPtr;
    void *entry;
    void *entry_gc;
    void *child;
    s32 i;
    s32 idx;
    s32 randomWord;
    s32 parity;
    s32 timer;
    s32 value;
    s32 tableOff;
    u16 tableA;
    
    u32 tableIndex;
    u8 *temp;
    anim = *(s32 *)(self + 0x38);

    work = *(u8 **)(self + 0x3C);
    state = work + 0x48;
    sub_08011368(anim, work + 0x34, 5, 0);
    i = 2;
__repair_literal = 0;

    if (*(s16 *)(state + 0x1C) <= __repair_literal && *(s16 *)(state + 8) <= 0) {
        slotPtr = (void **)(work + 0x58);
        for (; i >= 0; i--) {
            if (*slotPtr != 0) {
                entry = *slotPtr;
                entry_gc = entry;
                entry = NULL;
                (((Field_u16 *) ((u8 *)entry_gc + 0x6C))->v) = (((Field_u16 *) ((u8 *)entry_gc + 0x6C))->v) | 1;
                *slotPtr = 0;
            }
            slotPtr++;
        }
        do { temp = self + 0x19;
        *(u8 *)(temp + (*(s16 *)(self + 0x22)) * 2) = 0;
        sub_080C31E4(self + 0x18, self + 0x22, *(s32 *)0x08671BB0); } while (0);
        return;
    }

    g = (u8 *)0x02025FF0;
    randomWord = *(s32 *)(g + 0x189C);
    parity = ((randomWord + (s32)((u32)randomWord >> 0x1F)) >> 1) & 1;
    if (parity != 0) {
        *(s32 *)(work + 0x48) = 0x10000;
        timer = *(u16 *)(state + 8) - 1;
    } else {
        *(s32 *)(work + 0x48) = parity;
        timer = *(u16 *)(state + 8) - 1;
    }

    *(u16 *)(state + 8) = timer;
    if ((s32)(timer << 0x10) < 0) {
        u16 timer_a1;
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
        idx = idx * 4;
        *(void **)(state + 0x10 + idx) = child;
        if (child != 0) {
            tableOff = idx + (*(s16 *)(state + 0x20) * 0xC);
            tableA = *(s16 *)(0x080CE804 + tableOff);
            tableOff = *(s16 *)(0x080CE806 + tableOff);
            tableOff = ((s32)tableOff << 0x10) + (s32)0xFFFF8000;
            tableIndex = (*(u8 *)(g + 0x18A8) + 1) << 6;
            tableOff += *(s32 *)(0x02021E90 + 0x127C + tableIndex);
            if (tableOff < 0) {
                tableOff += 0xFFFF;
            }
            *(s16 *)((u8 *)child + 0x4C) = *(s16 *)(state + 0x1E) + tableA;
            *(s16 *)((u8 *)child + 0x54) = (s16)(tableOff >>= 0x10);
            *(void **)((u8 *)child + 0x5C) = self;
        }
        *(s16 *)(state + 8) = 8;
        timer_a1 = *(u16 *)(state + 0x1C) - 1;
        *(u16 *)(state + 0x1C) = __repair_store_halfword(timer_a1);
        if ((s32)((*(u16 *)(state + 0x1C)) << 0x10) == 0) {
            *(s16 *)(state + 8) = 0x10;
        }
    }
}
