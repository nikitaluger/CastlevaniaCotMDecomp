extern void applyEntityMovementAndCollision(void *entity, s32 accel, s32 height, s32 halfWidth, s32 width);
extern void sub_0801604C(void *obj);

void sub_0808EEC8(void *arg0, void *arg1)
{
    u8 *work;
    u8 *state;
    u8 *dst;
    u32 x;
    u32 y;
    s32 tmp;
    u32 t0;
    u32 t1;

    work = *(u8 **)((u8 *)arg0 + 0x3C);
    state = work + 0x34;

    if ((*(u16 *)((u8 *)arg1 + 2) & 6) != 0 &&
        *(u32 *)((u8 *)arg1 + 0x14) != 0 &&
        (*(u16 *)arg1 & 1) != 0 &&
        (*(u16 *)(work + 2) & 0x104) != 0 &&
        (tmp = *(s16 *)(state + 0xC)) == 0)
    {
        dst = *(u8 **)((u8 *)arg1 + 0x1C);
        *(u16 *)dst = *(u16 *)((u8 *)arg1 + 2);
        x = *(u32 *)(work + 8);
        y = *(u32 *)(work + 0xC);
        if (*(s32 *)((u8 *)arg1 + 0x14) > 0) { *(u32 *)(work + 0x10) = 0x4000; } else { *(u32 *)(work + 0x10) = 0xFFFFC000; }

        applyEntityMovementAndCollision(work, 0x16C1, 0x1F0000, 0x100000, 0xF0000);

        if (*(u16 *)(work + 2) & 0x400)
        {
            sub_0801604C(arg1);
            *(u32 *)(work + 8) = x;
            *(u32 *)(work + 0xC) = y;
            *(u32 *)(work + 0x10) = tmp;
            applyEntityMovementAndCollision(work, 0x16C1, 0x1F0000, 0x100000, 0xF0000);
            *(u32 *)(work + 8) = x;
            *(u32 *)(work + 0xC) = y;
            *(u16 *)(work + 2) |= 0x400;
        }
        else
        {
            dst = *(u8 **)((u8 *)arg1 + 0x1C);
            t0 = *(u32 *)((u8 *)arg1 + 0xC) - (*(u32 *)((u8 *)arg1 + 4) + *(u32 *)((u8 *)arg1 + 0x14));
            t1 = (*(u32 *)(work + 8) & 0xFFFF0000) - (x & 0xFFFF0000);
            *(u32 *)(dst + 4) = t0 + t1;
            t0 = *(u32 *)((u8 *)arg1 + 8) + *(u32 *)((u8 *)arg1 + 0x18);
            *(u32 *)(dst + 8) = *(u32 *)((u8 *)arg1 + 0x10) - t0;
            dst = *(u8 **)(state + 4);
            *(u16 *)(dst + 4) = (*(u32 *)(work + 8) & 0xFFFF0000) >> 16;
            dst = *(u8 **)(state + 4);
            *(u16 *)(dst + 6) = ((*(u32 *)(work + 0xC) & 0xFFFF0000) >> 16) - 0xF;
        }

        dst = *(u8 **)((u8 *)arg1 + 0x1C);
        *(u16 *)dst |= 0x100;
        *(u16 *)(state + 0xC) = 1;
        *(u32 *)(work + 0x10) = 0;
        *(u32 *)(dst + 0x10) = 0;
        *(u32 *)(dst + 0xC) = 0;
        if (*(u16 *)(work + 2) & 0x601)
        {
            if (*(s16 *)(state + 0xE) == 2)
                *(u16 *)(state + 0xE) = 3;
        }
        else
        {
            if (*(s16 *)(state + 0xE) == 0)
                *(u16 *)(state + 0xE) = 1;
        }
    }
    else
    {
        if (*(u16 *)((u8 *)arg1 + 2) & 1)
            *(u16 *)((u8 *)arg1 + 2) |= 0x400;
        sub_0801604C(arg1);
    }
}
