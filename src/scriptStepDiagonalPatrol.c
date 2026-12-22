extern void stepAnimationTimer(s32, s32, void *, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_0801165C(void *, s32);

void scriptStepDiagonalPatrol(void *arg0)
{
    u32 *sprite = *(u32 **)((u8 *)arg0 + 0x38);
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    u8 *status = work + 0x34;
    u8 *part = work + 0x48;
    s32 val;
    u8 p8;
    s32 count = 0;
    s32 result;

    sub_0801165C(work, 0);

    switch (part[8])
    {
    case 0:
        *(s32 *)(work + 0x10) += 0x200;
        *(s32 *)(work + 0x14) += (s32)0xFFFFFF00;
        break;
    case 1:
        *(s32 *)(work + 0x10) += 0x200;
        *(s32 *)(work + 0x14) += 0x100;
        break;
    case 2:
        *(s32 *)(work + 0x10) += (s32)0xFFFFFE00;
        *(s32 *)(work + 0x14) += 0x100;
        break;
    case 3:
        *(s32 *)(work + 0x10) += (s32)0xFFFFFE00;
        *(s32 *)(work + 0x14) += (s32)0xFFFFFF00;
        break;
    }

    val = *(s32 *)(work + 0x10);
    if (val == 0 && !(part[8] & 1)) {
        part[8] = (part[8] + 1) & 3;
    } else if ((val == 0x8000 || val == (s32)0xFFFF8000) && (part[8] & 1)) {
        part[8] = (part[8] + 1) & 3;
    }

    stepAnimationTimer((s32)sprite, (s32)status, part, 0x0C, 8);

    {
        s32 counter = *(s32 *)(part + 0xC) + 1;
        *(s32 *)(part + 0xC) = counter;
        if (counter == 0xF0)
        {
            u8 *node = *(u8 **)((u8 *)arg0 + 0x30);
            while (node != NULL)
            {
                *(u8 *)(node + 0x6C) = 1;
                count++;
                *(u8 *)(node + 0x78) = count;
                node = *(u8 **)(node + 0x2C);
            }
            if (count == 0) {
                *(s32 *)(part + 0xC) = count;
            } else {
                *(s32 *)(part + 0xC) = 0x16C - 48 * (3 - count);
                *(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) = 0;
                {
                    s32 *cb = (s32 *)0x08671BB0;
                    invokeScriptStep((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, *cb);
                }
            }
        }
    }
}
