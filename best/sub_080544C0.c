extern s32 signedRemainder(s32, s32);
extern void *spawnBudgetedEffect(s32, s32);
extern void sub_080C31E4(void *, void *, s32);
extern u8 gMainWorkspace[];
extern s32 gMainObjTimerCallbacks;

struct ActionState_544C0 {
    s16 angle;
    u16 flags;
    u16 counter;
};

typedef struct Rec_sub_080544C0_spawned {
    u8 pad0[0x4C];
    s16 m4C;
    u8 pad4E[0x6];
    s16 m54;
    u8 pad56[0x6];
    s32 m5C;
    u8 pad60[0x24];
    u16 m84;
} Rec_sub_080544C0_spawned;
void sub_080544C0(void *self)
{
    u8 *actor = (u8 *)self;
    u16 *owner = *(u16 **)(actor + 0x38);
    u8 *work = *(u8 **)(actor + 0x3C);
    struct ActionState_544C0 *angleState = (struct ActionState_544C0 *)(work + 0x48);
    s32 zero;
    s32 *p;

    angleState->counter--;
    zero = 0;
    if ((s16)angleState->counter > 0) {
        s16 r = signedRemainder(*(s16 *)&angleState->counter, 3);
        switch (r) {
        case 0:
            *owner = (*owner & 0x0FFF) | 0xF000;
            break;
        case 1:
            *owner = (*owner & 0x0FFF) | 0xD000;
            break;
        }
    } else {
        Rec_sub_080544C0_spawned *spawned;
        u8 *ws = gMainWorkspace;
        spawned = spawnBudgetedEffect(*(s32 *)(ws + 0x1870), 0x153);
        if (spawned != 0) {
            s32 wy;
            s16 angle = *(s16 *)((u8 *)angleState + zero);
            if (angle < 0) {
                s32 wx = *(s32 *)(work + 8);
                if (wx < 0) {
                    wx += 0xFFFF;
                }
                spawned->m4C = (s16)(wx >> 16) - 0x19;
                spawned->m5C = 0xFFFD0000;
            } else {
                s32 wx = *(s32 *)(work + 8);
                if (wx < 0) {
                    spawned->m4C = (s16)((wx + 0xFFFF) >> 16) + 0x19;
                    spawned->m5C = 0x30000;
                } else {
                    spawned->m4C = (s16)(wx >> 16) + 0x19;
                    spawned->m5C = 0x30000;
                }
            }
            wy = *(s32 *)(work + 0xC);
            if (wy < 0) {
                wy += 0xFFFF;
            }
            spawned->m54 = (s16)(wy >> 16) + 4;
            spawned->m84 = *(u16 *)(work + 0x1C);
        }
        angleState->counter = 0x5A;
        *(u8 *)(actor + *(s16 *)(actor + 0x22) * 2 + 0x19 + zero) = zero;
        p = &gMainObjTimerCallbacks;
        sub_080C31E4(actor + 0x18, actor + 0x22, *p);
    }
}
