extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 sub_08014A6C(void *, s32, s32, s32);
extern void sub_080269D4(void *, s32);
extern void sub_080269A8(void *, s32);
extern s32 sub_08014114(s32, s32, u16, s32, u16, u16);
extern s32 sub_08026A04(void *);
extern s32 getSpriteFacingSign(void *);
extern s32 signOf(s32);
extern s32 sub_08014A04(void *, s32, s32, s32, s32);
extern void setRandomMotionOffsets(void *, void *);
extern void sub_08014B1C(void *, void *, s32, s32);
extern void setSpriteFlip(void *, s32);
extern void _call_via_r3(void *, void *, s32, void *);

extern void *gScriptStepCallbacks;

struct MainWorkspaceSub261A8 {
    u8 _0[0x1728];
    s32 x;
    s32 y;
};
extern struct MainWorkspaceSub261A8 gMainWorkspace;

void sub_080261A8(void *arg0)
{
    u8 *sprite;
    u8 *work;
    u8 *state48;
    u8 *motion;

    sprite = *(u8 **)((u8 *)arg0 + 0x38);
    work = *(u8 **)((u8 *)arg0 + 0x3C);
    motion = work + 0x34;
    state48 = work + 0x48;
    setAnimationFrame(sprite, motion, 0, 1);

    if (*(s16 *)(state48 + 0x10) == 1)
    {
        if (sub_08014A6C(work, *(s32 *)(state48 + 0x38), 0x1800, 0) == 1)
        {
            u8 zero = 0;
            s16 z2 = 0;
            u16 dly = 0x168;
            (void)z2;
            *(u16 *)(state48 + 0x1C) = dly;
            *(s16 *)(state48 + 0x10) = 0;
            sub_080269D4(arg0, 0x20);
            sub_080269A8(arg0, 4);
            if (*(s16 *)(state48 + 0x1E) == 0)
            {
                s16 idx = *(s16 *)((u8 *)arg0 + 0x22);
                *(u8 *)((u8 *)arg0 + idx * 2 + 0x19) = zero;
                {
                    void **scriptTable = &gScriptStepCallbacks;
                    _call_via_r3((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, 2, *scriptTable);
                }
            }
            else
            {
                s16 idx = *(s16 *)((u8 *)arg0 + 0x22);
                *(u8 *)((u8 *)arg0 + idx * 2 + 0x19) = zero;
                {
                    void **scriptTable = &gScriptStepCallbacks;
                    _call_via_r3((u8 *)arg0 + 0x18, (u8 *)arg0 + 0x22, 3, *scriptTable);
                }
            }
        }
    }
    else
    {
        s32 timer;
        s32 z;

        timer = *(u16 *)(state48 + 0x1C);
        timer--;
        z = 0;
        *(u16 *)(state48 + 0x1C) = timer;
        if ((s16)timer < 0)
        {
            if (sub_08014114(*(s32 *)(work + 8), *(s32 *)(work + 0xC), 0, 0, 0, 0) == 1)
            {
                if (sub_08026A04(arg0) == 1)
                {
                    s32 facing = getSpriteFacingSign(sprite);
                    s32 signVal = signOf(*(s32 *)(work + 8));
                    if (facing == signVal)
                    {
                        *(u16 *)(state48 + 0x10) = 1;
                    }
                }
            }
            *(u16 *)(state48 + 0x1C) = 0x5A;
        }

        {
            s32 targetX;
            s32 targetY;
            targetX = gMainWorkspace.x + *(s32 *)(state48 + 8);
            targetY = gMainWorkspace.y + *(s32 *)(state48 + 0xC);
            if (sub_08014A04(work, targetX, targetY, 0x100000, 0x100000) == 1)
            {
                setRandomMotionOffsets(state48 + 8, state48 + 0xC);
            }
            sub_08014B1C(work, state48 + 0x34, targetX, targetY);
            {
                u32 angle;
                s32 result;
                angle = (*(u32 *)(state48 + 0x38) + 0x4000) & 0xFFFF;
                if (angle <= 0x7FFF)
                {
                    if ((s32)angle > 0x3FFF)
                    {
                        s32 val = 0x8000 - (s32)angle;
                        if (val < 0)
                            val += 31;
                        result = *(s32 *)(state48 + 0x18) + (val >> 5);
                    }
                    else
                    {
                        result = *(s32 *)(state48 + 0x18) + ((s32)angle >> 5);
                    }
                }
                else
                {
                    if ((s32)angle > 0xBFFF)
                    {
                        s32 val = 0x10000 - (s32)angle;
                        if (val < 0)
                            val += 31;
                        result = *(s32 *)(state48 + 0x18) - (val >> 5);
                    }
                    else
                    {
                        s32 val = (s32)angle - 0x8000;
                        if (val < 0)
                            val += 31;
                        result = *(s32 *)(state48 + 0x18) + (val >> 5);
                    }
                }
                *(u32 *)(state48 + 0x18) = result & 0xFFFF;
            }
            setSpriteFlip(sprite, *(s32 *)(state48 + 0x38));
        }
        (void)z;
    }
}

