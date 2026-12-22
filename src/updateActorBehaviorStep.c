extern u8 gMainWorkspace[];
extern void *spawnBudgetedEffect(s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 addFacingOffsetToX(void *, s32, s32);
void lookupAndCopyPoseAttrs(u32, void *, void *, void *);
void enableThreeGraphicSlots(void *);
s32 invokeScriptStep(void *, void *, s32);

/**
 * Per-frame actor update: refreshes the owner's graphic frame entries and animation track, spawns one
 * projectile when the sprite reaches a trigger frame, advances a script step when the owner status
 * asks for it, and finally hands the sprite and steer data to the effect helper.
 */
void updateActorBehaviorStep(u8 *actor) {
    u8 *entity = actor;
    void *sprite = *(void **)(entity + 0x38);
    void *owner = *(void **)(entity + 0x3C);
    u32 ownerAnimState = (u32)((u8 *)owner + 0x34);
    u8 *ownerSteer = (u8 *)owner + 0x48;
    void *projectile;
    enableThreeGraphicSlots((u8 *)owner + 0x54);
    stepAnimationTrack((s32)sprite, ownerAnimState);
    if (*(u8 *)(ownerSteer + 0x18) == 0 && *(u16 *)((u8 *)sprite + 0x28) == 0x70) {
        *(u8 *)(ownerSteer + 0x18) = 1;
        {
            u32 tableBase = (u32)gMainWorkspace;
            u32 objectIdOff = 0x1870;
            projectile = spawnBudgetedEffect(*(s32 *)(tableBase + objectIdOff), 0xE5);
        }
        if (projectile != 0) {
            *(s32 *)((u8 *)projectile + 0x4C) = addFacingOffsetToX(owner, (s32)sprite, 0xFFE10000);
            *(s32 *)((u8 *)projectile + 0x5C) = *(s32 *)((u8 *)owner + 0x0C) + 0xFFCC0000;
            if (*(u16 *)((u8 *)sprite + 2) & 0x10) {
                *(s32 *)((u8 *)projectile + 0x6C) = 0x80 << 5;
            } else {
                *(s32 *)((u8 *)projectile + 0x6C) = 0xE0 << 7;
            }
            *((u8 *)projectile + 0x7C) = 0;
        }
    }
    if (*(u8 *)ownerAnimState & 2) {
        s16 scriptIdx = *(s16 *)(entity + 0x22);
        s32 *callbackTable;
        *(u8 *)(entity + scriptIdx * 2 + 0x19) = 0;
        callbackTable = (s32 *)0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + 0x22, *callbackTable);
    }
    lookupAndCopyPoseAttrs(15, sprite, ownerSteer + 0x0C, (void *)0x080CEE1A);
}
