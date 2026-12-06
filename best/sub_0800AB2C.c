extern u8 gGameStatus[];
extern u8 gCameraState[];
extern void playSound(s32);
extern s32 sub_0800B8C4(void *, s32);
extern s32 sub_080103F0(u8);
extern void sub_080C31E8(void *, void *, s32, s32);

void sub_0800AB2C(void *arg0)
{
    u8 *gameStatus;
    u8 *camera;
    u8 *state;
    u8 v8;
    s32 result;
    u8 *slot;
    u8 *buf;
    u8 *a18;
    u8 *a22;
    s32 i;
    s32 idx;
    u32 *callback;

    gameStatus = gGameStatus;
    state = *(u8 **)((u8 *)arg0 + 0x3C);
    v8 = *(u8 *)(state + 0x638);
    if (v8 != 0) {
        result = sub_0800B8C4(arg0, 0);
        if (result != 0) goto done;
        camera = gCameraState;
        if (((*(u16 *)(camera + 0x146C)) & 1) != 0 &&
            sub_080103F0(*(u8 *)((u8 *)arg0 + 0x50)) != 0) {
            playSound(0x157);
            *(s8 *)((u8 *)arg0 + 0x5C) = (s8)result;
            slot = (u8 *)((u8 *)arg0 + 0x5C - 4);
            *slot = (u8)result;
            a18 = (u8 *)arg0 + 0x18;
            a22 = (u8 *)arg0 + 0x22;
            buf = state + 0x600;
            for (i = 0; i <= 7; i++) {
                u8 b = *(u8 *)(gameStatus + 1 + i);
                *(buf + i) = b;
                if ((b << 24) != 0) *slot = (u8)i;
            }
            if (*(u8 *)(buf + *slot) != 0) *slot = (u8)(*slot + 1);
            if ((s8)*slot == 8) *slot = (u8)(*slot - 1);
            *(u8 *)(state + 0x635) = 4;
            idx = (*(s16 *)a22) * 2;
            *(u8 *)((u8 *)arg0 + idx + 0x17) = 0;
            callback = (u32 *)0x08671BD8;
            sub_080C31E8(a18, a22, 0x10, *callback);
        }
    } else {
        camera = gCameraState;
        if ((*(u16 *)(camera + 0x146C) & 3) != 0) {
            playSound(0x159);
            *(u8 *)(state + 0x635) = v8;
            idx = (*(s16 *)((u8 *)arg0 + 0x22)) * 2;
            *(u8 *)((u8 *)arg0 + idx + 0x17) = v8;
            callback = (u32 *)0x08671BD8;
            sub_080C31E8((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, 0x10, *callback);
        }
    }
done:;
}
