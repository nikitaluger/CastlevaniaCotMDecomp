extern void playSound(s32);
extern void sub_0800EB44(u16, s32, u32);
extern void sub_080C31E8(void *, void *, s32, s32);

void sub_0800E96C(u8 *self)
{
    u8 *gs;
    u8 *cam;
    u8 *menu_1;
    u8 *menu_2;
    u8 *menu_3;
    u8 *cursor;
    u16 *slots[4];
    u32 offA;
    u32 offB;
    u32 offInput;
    u16 input;
    u16 mask;
    s8 cursorIdx;
    u16 selectedValue;
    u16 compareValue;
    s32 selected;
    u16 *levels;
    s32 duplicate;
    u32 i;
    u32 j;
    u32 *callback;
    u16 *temp;
    u16 *temp2;

    gs = (u8 *)0x02025368;
    offA = 0xEF << 2;
    offB = 0x3BE;
    temp2 = (u16 *)(gs + offA);
    temp = temp2;
    slots[0] = temp;
    slots[1] = (u16 *)(gs + offB);
    offA += 4;
    slots[2] = (u16 *)(gs + offA);
    offB += 4;
    slots[3] = (u16 *)(gs + offB);

    cam = (u8 *)0x02021E90;
    offInput = 0x1470;
    input = *(u16 *)(cam + offInput);
    mask = input & 0xC0;
    if (mask != 0xC0) {
        if (mask != 0) {
            playSound(0x140);
        }
        input = *(u16 *)(cam + offInput);
        menu_1 = (u8 *)0x020278D0;
        cursor = menu_1 + 0xFB;
        if ((input & 0x40) != 0) {
            *cursor = *cursor - 1;
        }
        if ((input & 0x80) != 0) {
            *cursor = *cursor + 1;
        }
        if ((s8)*cursor < 0) {
            *cursor = 3;
        }
        if ((s8)*cursor > 3) {
            *cursor = 0;
        }
    }

    input = *(u16 *)(cam + offInput);
    mask = input & 0x30;
    if (mask != 0x30 && mask != 0) {
        selected = 0;
        playSound(0x139);
        menu_2 = (u8 *)0x020278D0;
        cursor = menu_2 + 0xFB;
        cursorIdx = *(s8 *)cursor;
        selectedValue = *(volatile u16 *)slots[cursorIdx];
        switch (selectedValue) {
            case 2:
                selected = 1;
                break;
            case 0x100:
                selected = 2;
                break;
            case 0x200:
                selected = 3;
                break;
        }
        input = *(u16 *)(cam + offInput);
        if ((input & 0x20) != 0) {
            selected--;
        }
        if ((input & 0x10) != 0) {
            selected++;
        }
        selected &= 3;
        levels = (u16 *)0x080CB1D6;
        *slots[cursorIdx] = levels[selected];
    }

    input = *(u16 *)(cam + 0x146C);
    if ((input & 3) != 0) {
        duplicate = 0;
        i = 0;
        do {
            (void)&j;
            j = i + 1;
            if (j <= 3) {
                compareValue = *slots[i];
                {
                    u16 **walker = &slots[j];
                    u32 k = j;
                    do {
                        if (compareValue == **walker) {
                            duplicate = 1;
                        }
                        walker++;
                        k++;
                    } while (k <= 3);
                }
            }
            i = j;
        } while (i <= 3);
        if (duplicate != 0) {
            playSound(0x12D);
            sub_0800EB44(0x81E5, 2, 0xFC << 4);
            return;
        }
        playSound(0x14F);
        menu_3 = (u8 *)0x020278D0;
        *(s8 *)(menu_3 + 0x64) = (s8)duplicate;
        cursor = menu_3 + 0xFB;
        cursorIdx = *(s8 *)cursor;
        *(u8 *)(self + cursorIdx * 2 + 0x17) = (u8)duplicate;
        callback = (u32 *)0x08671BD8;
        do { sub_080C31E8(self + 0x18, self + 0x22, 0xE, (s32)*callback); } while (0);
    }
}
