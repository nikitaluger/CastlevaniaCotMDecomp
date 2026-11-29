extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern void _call_via_r2(void *, void *, void *);
extern void _call_via_r3(void *, void *, s32, void *);
extern u8 gMainWorkspace[];

struct MainWorkspace1728 { u8 _0[0x1728]; s32 delta; };

typedef void (*Callback)(void *, void *);

void sub_080545D0(u8 *actor) {
    u8 *work = *(u8 **)(actor + 0x3c);
    s16 *motion = (s16 *)(work + 0x48);
    s32 delta;
    s16 dirX;
    s16 temp;
    u8 *temp2;

    delta = ((struct MainWorkspace1728 *)gMainWorkspace)->delta - *(s32 *)(work + 8);
    temp = motion[0];
    dirX = temp;
    if (dirX < 0) {
        do { if (delta > (s32)0xFFF00000) return; } while (0);
    }
    if (dirX > 0) {
        if (delta <= (s32)0x000FFFFF) return;
    }
    if (absXFromFocus(*(s32 *)(work + 8)) > 0x00700000) return;
    do { if (absYFromFocus(*(s32 *)(work + 0xc)) > 0x00600000) {
        s32 r2 = -0x100;
        Callback **slot;
        if (motion[0] < 0) r2 += 0x100;
        temp2 = actor + 0x19;
        motion[1] = r2;
        *(u8 *)(temp2 + (*(s16 *)(actor + 0x22)) * 2) = 0;
        slot = (Callback **)0x08671BD0;
        _call_via_r2(actor + 0x18, actor + 0x22, *slot);
        return;
    } } while (0);
    if (--motion[2] > 0) return;
    motion[2] = 0x14;
    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
    {
        Callback **slot = (Callback **)0x08671BD0;
        _call_via_r3(actor + 0x18, actor + 0x22, 2, *slot);
    }
}
