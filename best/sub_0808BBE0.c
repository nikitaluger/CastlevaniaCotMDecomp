extern s32 signedRemainder(s32, s32);
extern void playSound(u16);
extern void *createChildObject(void *, s32);
extern volatile int postDisplaySprite(void *, void *, void *, u32, u32);
extern u8 gCameraState[];
extern u8 D_02025368[];
extern u8 D_02025FF0[];

void sub_0808BBE0(u8 *arg0, s32 arg1)
{
    u8 *d;
    u8 *ram;
    s32 id;
    u8 *cam_2;
    u16 v;
    s32 m;
    s32 m_1;
    u32 sel;

    d = D_02025368;
    ram = D_02025FF0;
    id = (ram[0x50] << 8) + ram[0x51];
    switch (id) {
        u32 *temp;
    case 2:
        cam_2 = gCameraState;
        *(u32 *)(cam_2 + 0x125C) = 1;
        v = *(u16 *)(cam_2 + (0x97 << 5));
        if (((0x80 << 7) & v) != 0)
            *(u16 *)(cam_2 + (0x97 << 5)) = (0x80 << 5) | v;
        break;
    case 0x105:
        m = signedRemainder(arg1, 0x18);
        if (*(u32 *)(ram + 0x58) == 0) {
            if (m == 0) postDisplaySprite((void *)1, (void *)0x0852F618, (void *)0x0600C000, 0x80 << 3, 0x10);
            else if (m == 8) postDisplaySprite((void *)1, (void *)0x0852FA18, (void *)0x0600C000, 0x80 << 3, 0x10);
            else if (m == 0x10) postDisplaySprite((void *)1, (void *)0x0852FE18, (void *)0x0600C000, 0x80 << 3, 0x10);
        } else {
            if (m == 0) postDisplaySprite((void *)1, (void *)0x08530218, (void *)0x0600C000, 0x80 << 3, 0x10);
            else if (m == 8) postDisplaySprite((void *)1, (void *)0x08530618, (void *)0x0600C000, 0x80 << 3, 0x10);
            else if (m == 0x10) postDisplaySprite((void *)1, (void *)0x08530A18, (void *)0x0600C000, 0x80 << 3, m);
        }
        break;
    case 0x501:
        ram = gCameraState;
        *(u32 *)(ram + 0x125C) = 1;
        temp = (u32 *)(ram + 0x1308);
        *temp = 0x80 << 9;
        *(u32 *)(ram + 0x130C) = 0x80 << 9;
        m = *(s16 *)(ram + 0x12BA); *(u16 *)(ram + 0x1314) = (0x80 << 1) - m;
        m_1 = *(s16 *)(ram + 0x12BE); *(u16 *)(ram + 0x1316) = 0x58 - m_1;
        *(u16 *)(ram + 0x1310) = 0x40;
        *(u16 *)(ram + 0x1312) = 0x58;
        *(u16 *)(ram + 0x1318) += 0x10;
        m = signedRemainder(arg1, 0x12);
        if (m == 0) postDisplaySprite((void *)1, (void *)0x0856B4A8, (void *)0x0600B000, 0xC0 << 2, 0x10);
        else if (m == 9) postDisplaySprite((void *)1, (void *)0x0856B7A8, (void *)0x0600B000, 0xC0 << 2, 0x10);
        break;
    case 0x508:
    case 0x509:
    case 0x50C:
    case 0x50F:
    case 0x512:
    case 0x518:
        m = signedRemainder(arg1, 0x12);
        if (m == 0) postDisplaySprite((void *)1, (void *)0x085763D0, (void *)0x0600C000, 0xB8 << 3, 0x10);
        else if (m == 9) postDisplaySprite((void *)1, (void *)0x08576990, (void *)0x0600C000, 0xB8 << 3, 0x10);
        break;
    case 0x600:
    case 0x601:
    case 0x602:
    case 0x603:
    case 0x605:
        m = signedRemainder(arg1, 0x28);
        if (m == 0) postDisplaySprite((void *)1, (void *)0x0857C500, (void *)0x0600C000, 0x90 << 1, 0x10);
        else if (m == 0xA) postDisplaySprite((void *)1, (void *)0x0857C620, (void *)0x0600C000, 0x90 << 1, 0x10);
        else if (m == 0x14) postDisplaySprite((void *)1, (void *)0x0857C740, (void *)0x0600C000, 0x90 << 1, 0x10);
        else if (m == 0x1E) postDisplaySprite((void *)1, (void *)0x0857C860, (void *)0x0600C000, 0x90 << 1, 0x10);
        break;
    case 0x702:
    case 0x714:
        m = signedRemainder(arg1, 0x98 << 1);
        if (m == 0x13) playSound(0x1BB);
        if (m == 0 || m == 0x26 || m == 0x4C || m == 0x72 || m == 0x98)
            postDisplaySprite((void *)1, (void *)0x0858433C, (void *)0x0600D000, 0xB0 << 4, 0x10);
        else if (m == 0x13 || m == 0x5F)
            postDisplaySprite((void *)1, (void *)0x08584E3C, (void *)0x0600D000, 0xB0 << 4, 0x10);
        else if (m == 0x39 || m == 0x85)
            postDisplaySprite((void *)1, (void *)0x0858593C, (void *)0x0600D000, 0xB0 << 4, 0x10);
        break;
    case 0x90B:
        m = signedRemainder(arg1, 0x24);
        if (m == 0) sel = 0x085C7198;
        else if (m == 9) sel = 0x085C7378;
        else if (m == 0x12) sel = 0x085C7558;
        else if (m == 0x1B) sel = 0x085C7738;
        else break;
        postDisplaySprite((void *)1, (void *)sel, (void *)0x0600E000, 0xF0 << 1, 0x10);
        break;
    case 0xA01:
    case 0xA03:
    case 0xA05:
    case 0xA06:
    case 0xA09:
    case 0xA0A:
    case 0xA0B:
        if (*(u8 *)(d + 0x3CF) == 1) {
            createChildObject(arg0, 0x84);
            *(u8 *)(d + 0x3CF) = 2;
        }
        m = signedRemainder(arg1, 0x1E);
        if (m == 0) postDisplaySprite((void *)1, (void *)0x085D6B90, (void *)0x0600C000, 0xF8 << 2, 0x10);
        else if (m == 0xA) postDisplaySprite((void *)1, (void *)0x085D6F70, (void *)0x0600C000, 0xF8 << 2, 0x10);
        else if (m == 0x14) postDisplaySprite((void *)1, (void *)0x085D7350, (void *)0x0600C000, 0xF8 << 2, 0x10);
        break;
    case 0xA0D:
        m = arg1 % 32;
        if (m == 0) postDisplaySprite((void *)1, (void *)0x085E2CC8, (void *)0x0600B400, 0x98 << 2, 0x10);
        else if (m == 8) postDisplaySprite((void *)1, (void *)0x085E2F28, (void *)0x0600B400, 0x98 << 2, 0x10);
        else if (m == 0x10) postDisplaySprite((void *)1, (void *)0x085E3188, (void *)0x0600B400, 0x98 << 2, m);
        else if (m == 0x18) postDisplaySprite((void *)1, (void *)0x085E33E8, (void *)0x0600B400, 0x98 << 2, 0x10);
        break;
    case 0xC01:
        switch (0x3FF & arg1) {
        case 0x100:
        case 0x180:
        case 0x184:
        case 0x280:
        case 0x284:
        case 0x340:
            sel = 0x085F08EC;
            break;
        case 0x102:
        case 0x182:
        case 0x186:
        case 0x282:
        case 0x286:
        case 0x342:
            sel = 0x085F09CC;
            break;
        default:
            return;
        }
        *(vu32 *)0x040000D4 = sel;
        *(vu32 *)0x040000D8 = 0x05000120;
        *(vu32 *)0x040000DC = 0x80000040;
        (void)*(vu32 *)0x040000DC;
        break;
    }
}
