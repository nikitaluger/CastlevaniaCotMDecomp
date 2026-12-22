extern void setAnimationFrame(s32, void *, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void *spawnBudgetedEffect(s32, s32);
extern s32 getSpriteFacingSign(void *);

typedef struct Rec_sub_08021DC4_result {
    u8 pad0[0x4C];
    s16 m4C;
    u8 pad4E[0x6];
    s16 m54;
    u8 pad56[0x16];
    u16 m6C;
    u8 pad6E[0xE];
    u16 m7C;
    u8 pad7E[0xE];
    void * m8C;
} Rec_sub_08021DC4_result;
void sub_08021DC4(void *arg0)
{
    u8 *obj = (u8 *)arg0;
    s32 parent = *(s32 *)(obj + 0x38);
    u8 *motion = *(u8 **)(obj + 0x3C);
    u8 *anim = motion + 0x34;
    u8 *state = motion + 0x48;
    u8 *temp;
    s32 i;

    setAnimationFrame(parent, anim, 5, 0);
    if (*(s16 *)(state + 0x1C) <= 0 && *(s16 *)(state + 8) <= 0) {
        void **scriptTable = (void **)0x08671BB0;
        u8 *stepPtr1 = obj + 0x18;
        u8 *stepPtr2 = obj + 0x22;
        u8 **slots = (u8 **)(motion + 0x58);
        for (i = 2; i >= 0; i--) {
            if (*slots != NULL) {
                *(u16 *)(*slots + 0x6C) |= 1;
                *slots = NULL;
            }
            slots++;
        }
        temp = obj + 0x19;
        *(u8 *)(temp + *(s16 *)(obj + 0x22) * 2) = 0;
        invokeScriptStep(stepPtr1, stepPtr2, (s32)*scriptTable);
        return;
    }
    {
        u32 wsBase = 0x02025FF0;
        u32 off189C = 0x189C;
        s32 v = *(s32 *)(wsBase + off189C);
        s32 idx;
        Rec_sub_08021DC4_result *result;
        s32 slotOffset;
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
        (void)&idx;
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
                i = *(s32 *)(motion + 8) + (((s32)*(s16 *)(effectTable + slotOffset)) << 16);
            } else {
                i = *(s32 *)(motion + 8) - (((s32)*(s16 *)(effectTable + slotOffset)) << 16);
            }
            temp = (void *) *(s32 *)(motion + 12); y = (u32) temp + (((s32)*(s16 *)(effectTable + idx * 4 + 2)) << 16);
            hi = i;
            if (hi < 0) {
                hi += 0xFFFF;
            }
            hi >>= 16;
            result->m4C = hi;
            hi = y;
            if (hi < 0) {
                hi += 0xFFFF;
            }
            hi >>= 16;
            result->m54 = hi;
            result->m8C = obj;
            result->m7C = *(u16 *)(motion + 0x1C);
            switch (idx) {
            case 0:
                result->m6C |= 16;
                break;
            case 1:
                result->m6C |= 32;
                break;
            case 2:
                result->m6C |= 64;
                break;
            }
        }
        *(u16 *)(state + 8) = 20;
        if ((s16)(--*(u16 *)(state + 0x1C)) == 0) {
            *(u16 *)(state + 8) = 40;
        }
    }
}
