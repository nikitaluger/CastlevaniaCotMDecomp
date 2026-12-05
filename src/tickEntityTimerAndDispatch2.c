s32 sub_08014938(void *);
s32 sub_08005820(s32);
s32 sub_08014900(void *);
s32 sub_08014990(void *);
void _call_via_r3(void *, void *, s32, s32);

extern s32 gScriptStepCallbacks;

/* Decrement an entity's counter; when it expires update its graphic flags, timer and velocity, then dispatch the next script step. */ void tickEntityTimerAndDispatch2(void *entity) {
    u8 *e = (u8 *)entity;
    u8 *gfx = *(u8 **)(e + 0x38);
    u8 *child = *(u8 **)(e + 0x3C);
    u8 *state = child + 0x48;
    s32 timer;

    timer = *(u16 *)(state + 0x16) - 1;
    *(u16 *)(state + 0x16) = timer;
    if ((s16)timer < 0) {
        if (sub_08014938(*(void **)(child + 8)) > 0) {
            *(u16 *)(gfx + 2) |= 0x10;
        } else {
            *(u16 *)(gfx + 2) &= 0xFFEF;
        }

        *(u16 *)(state + 0x1A) = sub_08005820(0x29) + 0x64;

        if (sub_08014900(*(void **)(child + 8)) > 0x300000) {
            if (sub_08014990(gfx) > 0)
                *(s32 *)(child + 0x10) = 0x80 << 7;
            else
                *(s32 *)(child + 0x10) = (s32)0xFFFFC000;
        } else {
            if (sub_08014990(gfx) > 0)
                *(s32 *)(child + 0x10) = (s32)0xFFFFC000;
            else
                *(s32 *)(child + 0x10) = 0x80 << 7;
        }

        *(u8 *)(e + *(s16 *)(e + 0x22) * 2 + 0x19) = 0;
        {
            s32 *scriptTable = &gScriptStepCallbacks;
            _call_via_r3(e + 0x18, e + 0x22, 0, *scriptTable);
        }
    }
}
