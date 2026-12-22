extern void spawnTimedRandomEffect(u8, void *);
extern void invokeScriptStep(void *, void *, s32, s32);

/* Advance a timed effect: spawn random effect, adjust paired values with clamping, decrement position, and advance script when done. */ void advanceTimedEffectScript(void *obj) {
    u8 *self = (u8 *)obj;
    u8 *data = *(u8 **)(self + 0x3C);
    s32 flag;
    u32 i;
    s32 *delta;
    s32 *entry;
    spawnTimedRandomEffect(*(u8 *)((u32 *)data + 0x91), data + 0x68);
    flag = 1;
    i = 0;
    {
        extern s32 D_08102214[];
        s32 *root = D_08102214;
        delta = root + 1;
    }
    entry = (s32 *)(data + 0x88);
    while (i <= 1) {
        s32 *o = (s32 *)*(void **)((u8 *)entry + 0x1c);
        s32 val = o[0x5c / 4];
        s32 d = *delta;
        o[0x5c / 4] = val - d;
        if (d < 0) {
            s32 *o2 = (s32 *)*(void **)((u8 *)entry + 0x1c);
            s32 val = o2[0x5c / 4];
            s32 limit = *entry;
            if (val > limit) {
                o2[0x5c / 4] = limit;
                goto next;
            }
        }
        if (*delta > 0) {
            s32 *o2 = (s32 *)*(void **)((u8 *)entry + 0x1c);
            s32 val = o2[0x5c / 4];
            s32 limit = *entry;
            if (val < limit) {
                o2[0x5c / 4] = limit;
                goto next;
            }
        }
        flag = 0;
    next:
        delta += 2;
        entry += 1;
        i++;
    }
    {
        s32 x = *(s32 *)(data + 0xc) + (s32)0xFFFFE000;
        *(s32 *)(data + 0xc) = x;
        if (x <= 0x6FFFFF) {
            *(s32 *)(data + 0xc) = 0x700000;
        } else {
            flag = 0;
        }
    }
    if (flag != 0) {
        *(u8 *)((u8 *)self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        {
            extern void _call_via_r3(void *, void *, s32, s32);
            s32 **slot = (s32 **)0x08671BD0;
            _call_via_r3(self + 0x18, self + 0x22, 2, *slot);
        }
    }
}
