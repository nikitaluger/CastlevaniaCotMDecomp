extern void moveEntityWithCollision(void *, s32);
extern void copyPoseAttrs(void *, void *);
extern void setAnimationFrame(s32, void *, u16, u8);
extern void stepAnimationTrack(s32, void *);
extern void spawnEffectSprites(u16 *, void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern u8 gScriptedEffectPartAttrs[];

/* Move the effect object, advance its animation, and on animation trigger spawn the effect sprites. */ void updateScriptedEffect(u8 *effect) {
    s32 parentObj = *(s32 *)(effect + 0x38);
    u8 *target = *(u8 **)(effect + 0x3C);
    u8 *targetSub = target + 0x34;
    u8 *targetState = target + 0x48;
    s32 *handlerTable;

    moveEntityWithCollision(target, 0x16C1);
    if (*(u16 *)(target + 2) & 4) {
        *(u8 *)(targetState + 4) = 2;
        {
            void *dst = *(void **)(target + 0x28);
            u8 *poseTable = gScriptedEffectPartAttrs;
            copyPoseAttrs(dst, poseTable + 0x10);
        }
        setAnimationFrame(parentObj, targetSub, 7, 0);
    }
    stepAnimationTrack(parentObj, targetSub);
    if (*(u8 *)targetSub & 2) {
        *(u8 *)(targetState + 4) = 3;
        setAnimationFrame(parentObj, targetSub, 10, 0);
        if (*(u16 *)((u8 *)parentObj + 2) & 0x10) {
            *(s32 *)(target + 8) += 0x210000;
        } else {
            *(s32 *)(target + 8) -= 0x210000;
        }
        *(s32 *)(targetState + 8) = *(s32 *)(target + 8);
        copyPoseAttrs(*(void **)(target + 0x28), (void *)(gScriptedEffectPartAttrs + *(u8 *)(targetState + 4) * 8));
        *(u8 *)(effect + *(s16 *)(effect + 0x22) * 2 + 0x19) = 0;
        handlerTable = (s32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
        invokeScriptStep((u8 *)effect + 0x18, (u8 *)effect + 0x22, *handlerTable);
    }
    spawnEffectSprites((u16 *)parentObj, target, targetState);
}
