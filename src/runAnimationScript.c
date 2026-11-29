/* Advance an animation script: scan its commands until one yields, copying the frame, attribute flags and visibility onto the target sprite. Returns -1 while scanning, 0 on the end command and 1 after a frame command. */ s32 runAnimationScript(u8 *script, u8 *sprite)
{
    s32 status;
    status = -1;
    for (;;) {
        u8 *command;
        command = (u8 *)(*(u32 *)(script + 8) + (*(u16 *)(script + 4)) * 4);
        if ((*(u16 *)command & 0x8000) != 0) {
            switch (*(u16 *)command & 0xF) {
                case 0:
                    if (*(u16 *)command & 0x2000) *(u16 *)(sprite + 2) |= 0x40;
                    else *(u16 *)(sprite + 2) &= 0xFFBF;
                    if (*(u16 *)command & 0x4000) *(u16 *)(sprite + 2) |= 0x80;
                    else *(u16 *)(sprite + 2) &= 0xFF7F;
                    if (*(u16 *)(command + 2) != 0xFFFF) *(u8 *)(sprite + 0x2A) |= 0x40;
                    else *(u8 *)(sprite + 0x2A) &= 0xBF;
                    status = 0;
                    break;
                case 1:
                    *(u16 *)(script + 4) = *(u16 *)(script + 4) + 1;
                    break;
                case 2:
                    *(u16 *)(script + 4) = 0;
                    break;
            }
        } else {
            if (*(u16 *)command & 0x2000) *(u16 *)(sprite + 2) |= 0x40;
            else *(u16 *)(sprite + 2) &= 0xFFBF;
            if (*(u16 *)command & 0x4000) *(u16 *)(sprite + 2) |= 0x80;
            else *(u16 *)(sprite + 2) &= 0xFF7F;
            *(u16 *)(script + 2) = *(u16 *)command & 0x1FFF;
            if (*(u16 *)(command + 2) != 0xFFFF) {
                *(u16 *)(sprite + 0x28) = *(u16 *)(command + 2);
                *(u8 *)(sprite + 0x2A) |= 0x40;
            } else {
                *(u8 *)(sprite + 0x2A) &= 0xBF;
            }
            *(u16 *)(script + 4) = *(u16 *)(script + 4) + 1;
            status = 1;
        }
        if (status >= 0) break;
    }
    return status;
}
