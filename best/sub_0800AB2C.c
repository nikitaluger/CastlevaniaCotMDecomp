extern u8 gCameraState[];
extern u8 D_02025368[];
extern u32 gScriptStepCallbacks[];
extern void sub_080C31E8(void *, void *, s32, u32);
extern s32 sub_0800B8C4(u8 *, s32);
extern s32 sub_080103F0(u32);
extern void sub_08005E80(u32);

void sub_0800AB2C(u8 *self)
{
    u32 base;
    u8 b;
    u32 t;
    u8 *cam;
    u8 *idxp;
    u32 i;
    s8 v;
    
    u8 *entry;
    u8 *entry_b1;

    base = *(volatile u32 *)(self + 0x3C);
    b = *(volatile u8 *)(base + (0xC7 << 3));
    if (b != 0) {
        t = sub_0800B8C4(self, 0);
        if (t == 0) {
            cam = gCameraState;
            if ((*(u16 *)(cam + 0x146C) & 1) != 0) {
                if (sub_080103F0(*(u8 *)(self + 0x50)) != 0) {
                    sub_08005E80(0x157);
                    *(u8 *)(self + 0x5C) = t;
                    *(u8 *)(self + 0x58) = t;
                    idxp = self + 0x58;
                    for (i = 0; i < 8; i++) {
                        if ((*(u8 *)(base + (0xC0 << 3) + i) = D_02025368[1 + i]) != 0)
                            *idxp = i;
                    }
                    v = *(s8 *)idxp;
                    if (*(u8 *)(base + (0xC0 << 3) + v) != 0)
                        *idxp = *idxp + 1;
                    b = *idxp;
                    if (*(s8 *)idxp == 8)
                        *idxp = b - 1;
                    *(u8 *)(base + 0x635) = 4;
                    entry = self + *(s16 *)(self + 0x22) * 2;
                    entry[0x17] = 0;
                    sub_080C31E8(self + 0x18, self + 0x22, 0x10, gScriptStepCallbacks[2]);
                }
            }
        }
    } else {
        cam = gCameraState;
        if ((*(u16 *)(cam + 0x146C) & 3) != 0) {
            sub_08005E80(0x159);
            *(u8 *)(base + 0x635) = b;
            entry_b1 = self + *(s16 *)(self + 0x22) * 2;
            entry_b1[0x17] = b;
            sub_080C31E8(self + 0x18, self + 0x22, 0x10, gScriptStepCallbacks[2]);
        }
    }
}
