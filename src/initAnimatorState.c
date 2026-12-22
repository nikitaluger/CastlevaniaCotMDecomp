void updateType1ABObjects(void);
void activateType1AAObjects(void);
void sub_080B06A4(s32);
s32 setObjectAnimation(s32, s32, s32, s32);
void invokeScriptStep(void *, void *, s32);

/** Init/reset step for an animated object: clears the pose and linked-state
 *  bytes, sets the work-state bytes (+0x95 = 0x10, +0x94 = 8), runs the global
 *  resets, feeds the three words at work+0x68 through sub_080B06A4, starts the
 *  animator, then clears the script-step byte and advances to the next step. */
void initAnimatorState(void *actor)
{
    u32 slot;
    s32 word;
    void *work;
    void *part;
    s32 sprite;
    void *animator;
    s32 *scriptTable;

    sprite = *(s32 *)((s8 *)actor + 0x38);
    work = *(void **)((s8 *)actor + 0x3C);
    animator = (s8 *)work + 0x34;
    part = (s8 *)work + 0x48;
    *(u8 *)((s8 *)part + 0x10) = 0;
    *(u8 *)((s8 *)part + 0x11) = 0;
    *(u8 *)((s8 *)work + 0x95) = 0x10;
    *(u8 *)((s8 *)work + 0x94) = 8;
    part = *(void **)((s8 *)work + 0x28);
    *(u8 *)((s8 *)part + 1) = 0;
    updateType1ABObjects();
    activateType1AAObjects();
    slot = 0;
    work = (s8 *)work + 0x68;
    do {
        word = *(s32 *)work;
        work = (s8 *)work + 4;
        sub_080B06A4(word);
        slot++;
    } while (slot <= 2);
    setObjectAnimation(sprite, (s32)animator, 6, 0);
    *(s8 *)(((s8 *)(((*(s16 *)((s8 *)actor + 0x22)) * 2) + actor)) + 0x19) = 0;
    scriptTable = (s32 *)0x08671BB0;
    invokeScriptStep((s8 *)actor + 0x18, (s8 *)actor + 0x22, *scriptTable);
}
