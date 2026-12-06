extern void sub_080C31E8(void *, void *, u16, s32);

void sub_08051FD8(u8 *self, u8 *cfg)
{
    s32 span;
    s8 dir;
    u32 i;
    u32 idx;
    u32 base;
    u32 counter;
    u32 end;
    s32 *dst;
    s32 *srcA;
    s32 *srcB;
    s32 *srcC;
    s32 *srcD;
    u32 *callback;

    dir = *(s8 *)(cfg + 6);
    if (dir > 0) {
        span = dir;
    } else if (dir < 0) {
        span = -dir;
    } else {
        span = dir;
    }
    dst = (s32 *)(cfg + 0x60);
    srcA = (s32 *)(cfg + 0x10);
    srcB = (s32 *)(cfg + 0x34);
    srcC = (s32 *)(cfg + 0xB0);
    srcD = (s32 *)(cfg + 0xD4);
    for (i = 0; i <= 8; i++) {
        if (*(volatile s8 *)(cfg + 6) > 0) {
            idx = 8 - i;
        } else {
            idx = i;
        }
        base = idx * (u32)span;
        counter = *(volatile u8 *)(cfg + 4);
        end = base + *(volatile u8 *)(cfg + 5) - 1;
        if (counter >= base && counter < end) {
            dst[0] += *srcA;
            dst[0x24 / 4] += *srcB;
        } else if (counter == end) {
            dst[0] = *srcC;
            dst[0x24 / 4] = *srcD;
        }
        dst++;
        srcA++;
        srcB++;
        srcC++;
        srcD++;
    }
    *(u8 *)(cfg + 4) = *(u8 *)(cfg + 4) + 1;
    if (*(u8 *)(cfg + 4) == (u32)span * 9 + *(u8 *)(cfg + 5)) {
        *(u8 *)(self + (*(s16 *)(self + 0x22)) * 2 + 0x19) = 0;
        callback = (u32 *)0x08671BD0;
        sub_080C31E8(self + 0x18, self + 0x22, *(u16 *)(cfg + 2), (s32)*callback);
    }
}
