extern u8 gGameStatus[];
extern u8 gMainWorkspace[];
extern void playSound(u16);
extern void *sub_0806D24C(s32, s32, u32, s32);
extern void *spawnEntity(s32, s32, u32, s32);
extern void spawnScaledEffect(u8 *, s32);

void sub_08086744(u8 *entity_in, u8 *work, u8 *state, s32 selector)
{
  u8 * entity;
    u32 idx;
    u8 *gs = gGameStatus;
    u8 *ws = gMainWorkspace;

    idx = ws[0x14EE] - 0x14;
  entity = entity_in;
    if (idx > 0x46)
        return;

    switch (idx) {
    case 0x00:
    case 0x01:
        return;
    case 0x05:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                *(u32 *)(ws + 0x14F4) = 1;
                *(u32 *)(ws + 0x1830) = 1;
                *(u32 *)(ws + 0x183C) = 0;
                spawnScaledEffect(state, 1);
            }
        }
        if (*(u16 *)(work + 0x2C) == 8) {
            if (*(u32 *)(ws + 0x14F4) == 1) {
                *(u32 *)(ws + 0x14F4) = 2;
                *(u32 *)(ws + 0x1830) = 0;
            }
        }
        return;
    case 0x02:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                spawnEntity((s32)entity, 0x32, 0x0A, 0x12);
                spawnEntity((s32)entity, 0x32, 0x0A, 0x12);
                spawnEntity((s32)entity, 0x32, 0x0A, 0x12);
            }
        }
        return;
    case 0x34:
        if (*(u16 *)(work + 0x2C) == 1) {
            if (*(u16 *)(work + 0x2A) == 2)
                playSound(0x1A2);
        }
        if (*(u16 *)(work + 0x2C) == 5) {
            if (*(u16 *)(work + 0x2A) == 4)
                playSound(0x1A2);
        }
        if (*(u16 *)(work + 0x2C) == 8) {
            if (*(u16 *)(work + 0x2A) == 3)
                playSound(0x1A3);
        }
        if (*(u16 *)(work + 0x2C) == 0xD) {
            if (*(u16 *)(work + 0x2A) == 3)
                playSound(0x1A4);
        }
        {
            u32 v;
            if (*(u32 *)(ws + 0x24) != 0) {
                if (*(u16 *)(gs + 0x3BC) & *(u16 *)(ws + 0x28))
                    goto case_34_sm;
            } else {
                if (*(u16 *)0x020232FC & *(u16 *)(gs + 0x3BC))
                    goto case_34_sm;
            }
            goto case_34_f2;
        case_34_sm:
            v = *(u32 *)(ws + 0x14F4);
            if (v != 8) {
                if ((s32)v <= 8) {
                    if (v == 5) {
                *(u32 *)(ws + 0x14F4) = 8;
            } else {
                goto case_34_f2;
            }
                } else {
                if (v == 0xD)
                    *(u32 *)(ws + 0x14F4) = 0x63;
                else
                    goto case_34_f2;
            }
            } else {
                *(u32 *)(ws + 0x14F4) = 0xD;
            }
        case_34_f2:
            if ((u32)*(u16 *)(work + 0x2C) == *(u32 *)(ws + 0x14F4))
                *(u32 *)(ws + 0x1514) = 1;
        }
        return;
    case 0x3D:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r = sub_0806D24C((s32)entity, 0x3D, 0x0A, 0x12);
                if (r)
                    *(u32 *)((u8 *)r + 0x7C) = 0;
                *(u32 *)(ws + 0x14F4) = 1;
                playSound(0xD0);
            }
        }
        return;
    case 0x3E:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r;
                r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 1;
                r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 2;
                r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 3;
            }
        }
        return;
    case 0x3F:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r;
                r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 4;
                r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 5;
                r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 6;
            }
        }
        return;
    case 0x40:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                spawnEntity((s32)entity, 0x3E, 0x0A, 0x12);
            }
        }
        return;
    case 0x41:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r;
                do {
r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = *(u32 *)(ws + 0x14F8) + 7;
                *(u32 *)(ws + 0x14F8) = *(u32 *)(ws + 0x14F8) + 1;
                if ((s32)*(u32 *)(ws + 0x14F8) > 7)
                    *(u32 *)(ws + 0x14F8) = 0;
} while (0);
                do {
r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = *(u32 *)(ws + 0x14F8) + 7;
                *(u32 *)(ws + 0x14F8) = *(u32 *)(ws + 0x14F8) + 1;
                if ((s32)*(u32 *)(ws + 0x14F8) > 7)
                    *(u32 *)(ws + 0x14F8) = 0;
} while (0);
                do {
r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = *(u32 *)(ws + 0x14F8) + 7;
                *(u32 *)(ws + 0x14F8) = *(u32 *)(ws + 0x14F8) + 1;
                if ((s32)*(u32 *)(ws + 0x14F8) > 7)
                    *(u32 *)(ws + 0x14F8) = 0;
                *(u32 *)(ws + 0x14F4) = 1;
} while (0);
            }
        }
        return;
    case 0x42:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                spawnEntity((s32)entity, 0x40, 0x0A, 0x12);
            }
        }
        return;
    case 0x43:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r = spawnEntity((s32)entity, 0x3D, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0x10;
            }
        }
        return;
    case 0x45:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                spawnEntity((s32)entity, 0x42, 0x0A, 0x12);
            }
        }
        return;
    case 0x46:
        if (*(u16 *)(work + 0x2C) == 6) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0x80;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0x40;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0xC0;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0x20;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0xA0;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0x60;
                r = spawnEntity((s32)entity, 0x43, 0x0A, 0x12);
                if (r) *(u32 *)((u8 *)r + 0x7C) = 0xE0;
                *(u32 *)(ws + 0x14F4) = 1;
            }
        }
        return;
    case 0x36:
        if (*(u16 *)(work + 0x2C) == 0xD) {
            if (*(u32 *)(ws + 0x14F4) == 0) {
                void *r = sub_0806D24C((s32)entity, 0x3D, 0x0A, 0x12);
                if (r)
                    *(u32 *)((u8 *)r + 0x7C) = 0x11;
                playSound(0xE6);
                *(u32 *)(ws + 0x14F4) = 1;
            }
        }
        return;
    default:
        return;
    }
}
