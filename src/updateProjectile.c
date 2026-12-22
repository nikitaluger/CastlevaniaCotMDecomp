void stepAnimationTrack(s32, void *);
void setAnimationFrame(s32, void *, s32, s32);
void executeMoveCommand(void *, s32, s32);
void releaseHeldObject(void *);
void sub_08005E80(s32);
void invokeScriptStep(void *, void *, s32);

/* Projectile update: integrate its motion and, when it touches the ground or
 * any collision flag is set, stop it, play its burst animation and sound
 * 0x18D, then run the next script command. */
/**
 * Projectile update: integrate its motion and, when it touches the ground or any collision flag is
 * set, stop it, play its burst animation and sound 0x18D, then run the next script command.
 */
void updateProjectile(void *projectile) {
    s32 sprite = *(s32 *)((u8 *)projectile + 0x38);
    u8 *work = *(u8 **)((u8 *)projectile + 0x3C);
    u8 *animation = work + 0x34;

    stepAnimationTrack(sprite, animation);
    executeMoveCommand(work, 0, 0);
    if ((1 & *(u16 *)(*(u8 **)(work + 0x28) + 0x14)) || (*(u16 *)(work + 2) != 0)) {
        void **callbackTable;
        releaseHeldObject(projectile);
        *(u32 *)(work + 0x10) = 0;
        *(u32 *)(work + 0x14) = 0;
        setAnimationFrame(sprite, animation, 0x1F, 0);
        sub_08005E80(0x18D);
        ((u8 *)projectile + (*(s16 *)((u8 *)projectile + 0x22)) * 2)[0x19] = 0;
        callbackTable = (void **)0x08671BB0;
        invokeScriptStep((u8 *)projectile + 0x18, (u8 *)projectile + 0x22, (s32)*callbackTable);
    }
}
