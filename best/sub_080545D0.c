extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern void invokeScriptStep(void *, void *, void *);
extern void _call_via_r3(void *, void *, s32, void *);
extern u8 gMainWorkspace[];

struct MainWorkspace1728 { u8 _0[0x1728]; s32 delta; };

typedef void (*Callback)(void *, void *);

void sub_080545D0(u8 *actor) {
    u8 *work;
    s16 *motion;
    s32 delta;
    s16 dirX;
    work = *(u8 **)(actor + 0x3c);
    motion = (s16 *)(work + 0x48);
    delta = ((struct MainWorkspace1728 *)gMainWorkspace)->delta - *(s32 *)(work + 8);
    dirX = motion[0];

    if ((dirX < 0 && delta > (s32)0xFFF00000) ||
        (dirX > 0 && delta <= 0x000FFFFF) ||
        (absXFromFocus(*(volatile s32 *)(work + 8)) > 0x00700000) ||
        (absYFromFocus(*(s32 *)(work + 0xc)) > 0x00600000)) {
        motion[1] = motion[0] < 0 ? 0x100 : -0x100;
        *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
        {
            Callback **slot;
            slot = (Callback **)0x08671BD0;
            do { invokeScriptStep(actor + 0x18, actor + 0x22, *slot); } while (0);
        }
        return;
    }
    if (--motion[2] > 0) return;
    do { motion[2] = 0x14; } while (0);
    *(u8 *)(actor + (*(s16 *)(actor + 0x22)) * 2 + 0x19) = 0;
    {
        Callback **slot;
        slot = (Callback **)0x08671BD0;
        do { do { do { _call_via_r3(actor + 0x18, actor + 0x22, 2, *slot); } while (0); } while (0); } while (0);
    }
}
