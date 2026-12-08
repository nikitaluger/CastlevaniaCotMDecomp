extern void setAnimationFrame(s32, void *, s32, s32);
extern void startScriptStep(void *, void *, s32);
extern void *spawnBudgetedEffect(s32, s32);
extern s32 getSpriteFacingSign(void *);

void sub_08021DC4(void *arg0)
{
    u8 *obj = (u8 *)arg0;
    s32 parent = *(s32 *)(obj + 0x38);
    u8 *motion = *(u8 **)(obj + 0x3C);
    u8 *anim = motion + 0x34;
    u8 *state = motion + 0x48;

    setAnimationFrame(parent, anim, 5, 0);
    if (*(s16 *)(state + 0x1C) <= 0 && *(s16 *)(state + 8) <= 0) {
        void **scriptTable = (void **)0x08671BB0;
        u8 *stepPtr1 = obj + 0x18;
        u8 *stepPtr2 = obj + 0x22;
        u8 **slots = (u8 **)(motion + 0x58);
        s32 i;
        for (i = 2; i >= 0; i--) {
            if (*slots != NULL) {
                *(u16 *)(*slots + 0x6C) |= 1;
                *slots = NULL;
            }
            slots++;
        }
        *(u8 *)(obj + *(s16 *)(obj + 0x22) * 2 + 0x19) = 0;
        startScriptStep(stepPtr1, stepPtr2, (s32)*scriptTable);
        return;
    }
    {
        u32 wsBase = 0x02025FF0;
        u32 off189C = 0x189C;
        s32 v = *(s32 *)(wsBase + off189C);
        s32 idx;
        u8 *result;
        s32 slotOffset;
        s32 x;
        s32 y;
        u32 effectTable = 0x080CE838;

        if ((v / 2) & 1) {
            *(s32 *)state = 0x10000;
        } else {
            *(s32 *)state = 0;
        }
        if ((s16)(--*(u16 *)(state + 8)) >= 0) {
            return;
        }
        idx = 3 - *(s16 *)(state + 0x1C);
        {
            u32 off1870 = 0x1870;
            result = (u8 *)spawnBudgetedEffect(*(s32 *)(wsBase + off1870), 0xA0);
        }
        slotOffset = idx * 4;
        *(void **)(state + 0x10 + slotOffset) = result;
        if (result != NULL) {
            s32 hi;
            u8 *field;
            if (getSpriteFacingSign((void *)parent) < 0) {
                x = *(s32 *)(motion + 8) + (((s32)*(s16 *)(effectTable + slotOffset)) << 16);
            } else {
                x = *(s32 *)(motion + 8) - (((s32)*(s16 *)(effectTable + slotOffset)) << 16);
            }
            y = *(s32 *)(motion + 12) + (((s32)*(s16 *)(effectTable + idx * 4 + 2)) << 16);
            hi = x;
            if (hi < 0) {
                hi += 0xFFFF;
            }
            hi >>= 16;
            *(s16 *)(result + 0x4C) = hi;
            hi = y;
            if (hi < 0) {
                hi += 0xFFFF;
            }
            hi >>= 16;
            *(s16 *)(result + 0x54) = hi;
            *(void **)(result + 0x8C) = obj;
            *(u16 *)(result + 0x7C) = *(u16 *)(motion + 0x1C);
            switch (idx) {
            case 0:
                *(u16 *)(result + 0x6C) |= 16;
                break;
            case 1:
                *(u16 *)(result + 0x6C) |= 32;
                break;
            case 2:
                *(u16 *)(result + 0x6C) |= 64;
                break;
            }
        }
        *(u16 *)(state + 8) = 20;
        if ((s16)(--*(u16 *)(state + 0x1C)) == 0) {
            *(u16 *)(state + 8) = 40;
        }
    }
}
