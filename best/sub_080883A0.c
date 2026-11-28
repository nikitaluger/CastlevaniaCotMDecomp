extern void startEffectTimer(void *, s32, void *);
extern void sub_080C31E4(void *, void *, s32);
extern void sub_080C31E0(void *, void *);
extern u8 gMainWorkspace[];
extern u8 gCameraState[];
extern u8 D_084FEB68[];
extern u8 D_084FEBF8[];
extern u8 gMainObjTimerCallbacks[];

void sub_080883A0(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *child = *(u8 **)(self + 0x6C);
    u8 *fx = *(u8 **)(self + 0x38);
    u8 *childVec = child + 4;
    s32 vel;
    s32 *msgPtr;

    *(u32 *)(fx + 0x24) = (u32)(void *)D_084FEB68;
    startEffectTimer(child + 0x20, 0, D_084FEBF8);
    {
        u8 *ws = gMainWorkspace;
        s32 *targetPtr = (s32 *)(ws + 0x1728);
        u8 *cam = gCameraState;
        u8 *idxPtr = ws + 0x18A8;
        s32 idx = (s32)(*idxPtr + 1);
        s32 threshold = (s32)*(s16 *)(cam + (idx << 6) + 0x1270) << 20;
        s32 targetVal = *targetPtr;

        if (targetVal < threshold) {
            *(u16 *)(fx + 2) |= 0x10;
            *(s32 *)(child + 4) = *(s32 *)(cam + 0x1278 + ((s32)(*idxPtr + 1) << 6)) + 0x1080000;
            vel = (s32)0xFFFF0000;
        } else {
            *(u16 *)(fx + 2) &= 0xFFEF;
            *(s32 *)(child + 4) = *(s32 *)(cam + ((s32)(*idxPtr + 1) << 6) + 0x1278) + (s32)0xFFF00000;
            vel = 0x10000;
        }
    }
    *(s32 *)(childVec + 8) = vel;
    *(s32 *)(childVec + 4) = 0x800000;
    *(s32 *)(childVec + 0x14) = 1;
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    msgPtr = (s32 *)gMainObjTimerCallbacks;
    sub_080C31E4(self + 0x18, self + 0x22, *msgPtr);

    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) + 1;
    sub_080C31E0(self, *(void **)(*(void **)(self + 0x14) + *(u8 *)(self + 0x18 + *(s16 *)(self + 0x22) * 2) * 4));
}
