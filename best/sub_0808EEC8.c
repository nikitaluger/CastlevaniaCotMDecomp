extern void applyEntityMovementAndCollision(void *entity, s32 accel, s32 height, s32 halfWidth, s32 width);
extern void sub_0801604C(void *obj);

typedef struct Rec_sub_0808EEC8_dst {
    u8 pad0[0x4];
    u32 m4;
    u32 m8;
    u32 mC;
    u32 m10;
} Rec_sub_0808EEC8_dst;
typedef struct Rec_sub_0808EEC8_dst_1 {
    u8 pad0[0x4];
    u16 m4;
} Rec_sub_0808EEC8_dst_1;
typedef struct Rec_sub_0808EEC8___repair_phase_dst {
    u8 pad0[0x6];
    u16 m6;
} Rec_sub_0808EEC8___repair_phase_dst;
void sub_0808EEC8(void *arg0, void *arg1)
{
    u8 *work;
    u8 *state;
    Rec_sub_0808EEC8_dst *dst;
    Rec_sub_0808EEC8_dst *dst_1_;
    Rec_sub_0808EEC8_dst_1 *dst_1;
Rec_sub_0808EEC8___repair_phase_dst *__repair_phase_dst;
    u32 x;
    u32 y;
    s32 tmp;
    u32 t0_1;
    u32 t0_2;
    u32 t1;
    u8 *temp;
    u8 *temp2;

    temp2 = *(u8 **)((u8 *)arg0 + 0x3C);
    temp = temp2;
    work = temp;
    state = work + 0x34;

    if ((*(u16 *)((u8 *)arg1 + 2) & 6) != 0 &&
        *(u32 *)((u8 *)arg1 + 0x14) != 0 &&
        (*(u16 *)arg1 & 1) != 0 &&
        (*(u16 *)(work + 2) & 0x104) != 0 &&
        (tmp = *(s16 *)(state + 0xC)) == 0)
    {
        do { dst_1_ = *(u8 **)((u8 *)arg1 + 0x1C);
        *(u16 *)dst_1_ = *(u16 *)((u8 *)arg1 + 2);
        x = *(u32 *)(work + 8); } while (0);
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
u32 __repair_branch_x_0 = x;

            Rec_sub_0808EEC8_dst *dst_a1;
            dst_a1 = *(u8 **)((u8 *)arg1 + 0x1C);
            t0_1 = *(u32 *)((u8 *)arg1 + 0xC) - (*(u32 *)((u8 *)arg1 + 4) + *(u32 *)((u8 *)arg1 + 0x14));
            t1 = (*(u32 *)(work + 8) & 0xFFFF0000) - (__repair_branch_x_0 & 0xFFFF0000);
            dst_a1->m4 = t0_1 + t1;
            t0_2 = *(u32 *)((u8 *)arg1 + 8) + *(u32 *)((u8 *)arg1 + 0x18);
            dst_a1->m8 = *(u32 *)((u8 *)arg1 + 0x10) - t0_2;
            dst_1 = *(u8 **)(state + 4);
            dst_1->m4 = (*(u32 *)(work + 8) & 0xFFFF0000) >> 16;
            __repair_phase_dst = *(u8 **)(state + 4);
            __repair_branch_x_0 = ((*(u32 *)(work + 0xC) & 0xFFFF0000) >> 16); __repair_phase_dst->m6 = __repair_branch_x_0 - 0xF;
        }

        dst = *(u8 **)((u8 *)arg1 + 0x1C);
        *(u32 *)(work + 0x10) = 0;
        *(u16 *)dst |= 0x100;
        *(u16 *)(state + 0xC) = 1;
        do { dst->m10 = 0; } while (0);
        do { do { do { dst->mC = 0; } while (0); } while (0); } while (0);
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
