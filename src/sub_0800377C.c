s32 sub_0800377C(u8 *runner, u8 *other)
{
    s32 result;
    result = -1;
    for (;;) {
        u8 *cmd;
        cmd = (u8 *)(*(u32 *)(runner + 8) + (*(u16 *)(runner + 4)) * 4);
        if ((*(u16 *)cmd & 0x8000) != 0) {
            switch (*(u16 *)cmd & 0xF) {
                case 0:
                    if (*(u16 *)cmd & 0x2000) *(u16 *)(other + 2) |= 0x40;
                    else *(u16 *)(other + 2) &= 0xFFBF;
                    if (*(u16 *)cmd & 0x4000) *(u16 *)(other + 2) |= 0x80;
                    else *(u16 *)(other + 2) &= 0xFF7F;
                    if (*(u16 *)(cmd + 2) != 0xFFFF) *(u8 *)(other + 0x2A) |= 0x40;
                    else *(u8 *)(other + 0x2A) &= 0xBF;
                    result = 0;
                    break;
                case 1:
                    *(u16 *)(runner + 4) = *(u16 *)(runner + 4) + 1;
                    break;
                case 2:
                    *(u16 *)(runner + 4) = 0;
                    break;
            }
        } else {
            if (*(u16 *)cmd & 0x2000) *(u16 *)(other + 2) |= 0x40;
            else *(u16 *)(other + 2) &= 0xFFBF;
            if (*(u16 *)cmd & 0x4000) *(u16 *)(other + 2) |= 0x80;
            else *(u16 *)(other + 2) &= 0xFF7F;
            *(u16 *)(runner + 2) = *(u16 *)cmd & 0x1FFF;
            if (*(u16 *)(cmd + 2) != 0xFFFF) {
                *(u16 *)(other + 0x28) = *(u16 *)(cmd + 2);
                *(u8 *)(other + 0x2A) |= 0x40;
            } else {
                *(u8 *)(other + 0x2A) &= 0xBF;
            }
            *(u16 *)(runner + 4) = *(u16 *)(runner + 4) + 1;
            result = 1;
        }
        if (result >= 0) break;
    }
    return result;
}
