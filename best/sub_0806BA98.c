extern void playSound(s32);
extern void sub_0806A7AC(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);

s32 sub_0806BA98(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3)
{
    u8 *gs;
    u8 *maskAddr;
    u8 *mw;
    u8 *mwAlias;
    u8 *cam;
    u32 off3C0;
    u32 off146C;
    u32 off146E;
    u32 off3C9;
    u32 off130;
    u16 flags;
    s32 idx;
    u32 *callback;

    gs = (u8 *)0x02025368;
    off3C0 = 0xF0 << 2;
    maskAddr = gs + off3C0;
    off3C9 = 0x3C9;
    cam = (u8 *)0x02021E90;
    off146C = 0x146C;
    off146E = 0x146E;
    mw = (u8 *)0x02025FF0;
    mwAlias = mw;

    if (*(volatile u32 *)(mwAlias + 0x24) != 0) {
        if ((*(u16 *)maskAddr & *(volatile u16 *)(mwAlias + 0x28)) == 0) {
            goto fail;
        }
    } else if ((*(u16 *)maskAddr & *(u16 *)(cam + off146C)) == 0) {
        goto fail;
    }
    if (*(volatile u32 *)(mwAlias + 0x24) != 0) {
        flags = *(volatile u16 *)(mwAlias + 0x2A);
    } else {
        flags = *(u16 *)(cam + off146E);
    }
    if ((flags & 0x20) == 0) {
        if (*(volatile u32 *)(mwAlias + 0x24) != 0) {
            if ((*(volatile u16 *)(mwAlias + 0x2A) & 0x10) == 0) {
                goto fail;
            }
        } else if ((*(u16 *)(cam + off146E) & 0x10) == 0) {
            goto fail;
        }
    }
    if (*(u8 *)(gs + off3C9) == 0) {
        goto fail;
    }
    playSound(0x6A);
    *(s32 *)(arg3 + 8) = 0;
    sub_0806A7AC(arg1, arg2, 0x1D);
    off130 = 0x98 << 1;
    *(u16 *)(*(u8 **)(arg2 + off130) + 0xE) = *(u16 *)0x02025648;
    *(s32 *)(arg2 + 0x64) = 0x11;
    idx = (*(s16 *)(arg0 + 0x22)) * 2;
    *(u8 *)(arg0 + idx + 0x19) = 0;
    callback = (u32 *)0x08671BD0;
    sub_080C31E8(arg0 + 0x18, arg0 + 0x22, 0x14, (s32)*callback);
    return 1;
fail:
    return 0;
}
