extern u8 gMainWorkspace[];
extern void *spawnBudgetedEffect(s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 addFacingOffsetToX(void *, s32, s32);
void sub_0803B140(u32, void *, void *, void *);
void sub_0803B194(void *);
s32 startScriptStep(void *, void *, s32);

void sub_08034C70(u8 *behav) {
    u8 *self = behav;
    void *target = *(void **)(self + 0x38);
    void *owner = *(void **)(self + 0x3C);
    u32 ownerInfo = (u32)((u8 *)owner + 0x34);
    u8 *ownerData = (u8 *)owner + 0x48;
    void *proj;
    sub_0803B194((u8 *)owner + 0x54);
    stepAnimationTrack((s32)target, ownerInfo);
    if (*(u8 *)(ownerData + 0x18) == 0 && *(u16 *)((u8 *)target + 0x28) == 0x70) {
        *(u8 *)(ownerData + 0x18) = 1;
        {
            u32 tableBase = (u32)gMainWorkspace;
            u32 objectIdOff = 0x1870;
            proj = spawnBudgetedEffect(*(s32 *)(tableBase + objectIdOff), 0xE5);
        }
        if (proj != 0) {
            *(s32 *)((u8 *)proj + 0x4C) = addFacingOffsetToX(owner, (s32)target, 0xFFE10000);
            *(s32 *)((u8 *)proj + 0x5C) = *(s32 *)((u8 *)owner + 0x0C) + 0xFFCC0000;
            if (*(u16 *)((u8 *)target + 2) & 0x10) {
                *(s32 *)((u8 *)proj + 0x6C) = 0x80 << 5;
            } else {
                *(s32 *)((u8 *)proj + 0x6C) = 0xE0 << 7;
            }
            *((u8 *)proj + 0x7C) = 0;
        }
    }
    if (*(u8 *)ownerInfo & 2) {
        s16 scriptIdx = *(s16 *)(self + 0x22);
        s32 *callbackTable;
        *(u8 *)(self + scriptIdx * 2 + 0x19) = 0;
        callbackTable = (s32 *)0x08671BB0;
        startScriptStep(self + 0x18, self + 0x22, *callbackTable);
    }
    sub_0803B140(15, target, ownerData + 0x0C, (void *)0x080CEE1A);
}
