s32 setObjectAnimationFrame(s32, s32, s32, s32);
s32 stepAnimationTrack(s32, s32);
s32 executeMoveCommand(void *, s32, s32);
s32 setSpriteFlipForDirection(s32, s32);
s32 sub_0803B0D8(void *, void *, s32);
s32 sub_0803B0F8(void *, s32, void *, s32);
s32 startScriptStep(void *, void *, s32);

/* Entity update: derive a facing-dependent displacement and pose (using the
 * table at 0x080CF070), advance the physics step and apply the animation to
 * the sprite; when the pose counter reaches 2, force animation 9 and clear the
 * script-phase byte. */
void sub_080383AC(void *entity) {
    s32 animator;
    s32 sprite;
    s32 *soundTable;
    void *component;
    void *pose;

    sprite = *(s32 *)((u8 *)entity + 0x38);
    component = *(void **)((u8 *)entity + 0x3C);
    animator = component + 0x34;
    pose = component + 0x48;
    sub_0803B0D8(component, pose, 0x3000);
    sub_0803B0F8(component, sprite, pose, 0x080CF070);
    executeMoveCommand(component, 0x16C1, 0);
    stepAnimationTrack(sprite, animator);
    setSpriteFlipForDirection(sprite, *(s32 *)((u8 *)component + 0x10));
    if (*(u8 *)((u8 *)pose + 4) == 2) {
        setObjectAnimationFrame(sprite, animator, 9, 0);
        *(s8 *)((s8 *)(*(s16 *)((u8 *)entity + 0x22) * 2 + entity) + 0x19) = 0;
        soundTable = (s32 *)0x08671BB0;
        startScriptStep(entity + 0x18, entity + 0x22, *soundTable);
    }
}
