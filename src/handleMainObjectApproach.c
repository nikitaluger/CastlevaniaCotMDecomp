extern void executeMoveCommand(void *, u32, u32);
extern void stepAnimationTrack(void *, void *);
extern void selectPoseParams(void *, void *);
extern s32 setAnimationFrame(s32, s32, s32, s32);
extern s32 absXFromFocus(s32);
extern s32 signOf(s32);
extern void invokeScriptStep(void *, void *, s32);

/* Advances a main-object approach state: moves, animates, and dispatches a timer callback when the target is in range or the wait expires. */ void handleMainObjectApproach(void *entity)
{
    u8 *self = (u8 *)entity;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *workState = *(u8 **)(self + 0x3C);
    u8 *animTrack = 0x34 + workState;
    u8 *poseAnim = workState + 0x48;
    u8 *phaseSlot;
u8 *__repair_phase_slot;
    s32 focusSign;

    executeMoveCommand(workState, 0x16C1, 0);
    stepAnimationTrack(sprite, animTrack);
    selectPoseParams(poseAnim, sprite);

    if (*animTrack & 2) {
        *(u32 *)(workState + 0x10) = (*(u16 *)(sprite + 2) & 0x10) ? 0x34000 : 0xFFFCC000;
        setAnimationFrame((s32)sprite, (s32)animTrack, 10, 1);
    }
    if (*(u32 *)(workState + 0x10) == 0)
        return;
    if (absXFromFocus(*(s32 *)(workState + 8)) <= 0xFFFFF)
        goto doAnim;
    focusSign = signOf(*(s32 *)(workState + 8));
    if (focusSign != ((*(u16 *)(sprite + 2) & 0x10) ? 1 : -1)) {
        if (absXFromFocus(*(s32 *)(workState + 8)) > 0x600000)
            goto doAnim;
    }
    phaseSlot = (u8 *)((u32)(*(s16 *)(self + 0x22) * 2) + (u32)self);
    if (phaseSlot[0x19] > 0x3C)
        goto doAnim;
    if ((*(u16 *)(workState + 2) & 3) == 0)
        return;
doAnim:
    setAnimationFrame((s32)sprite, (s32)animTrack, 7, 0);
    __repair_phase_slot = (u8 *)((u32)(*(s16 *)(self + 0x22) * 2) + (u32)self);
    __repair_phase_slot[0x19] = 0;
    {
        s32 *timerCallbacks = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *timerCallbacks);
    }
}
