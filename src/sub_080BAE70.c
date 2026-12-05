/*
 * Actor script step: animate the actor's vertical bob and update its attached
 * parts; at step 0x0C load effect graphic 0x1AB, at step 0x3C load graphic
 * 0x1AD plus tile set 0x08441630, then restart the animation and advance the
 * script.
 */
extern s32 sub_08005E80(s32 resource);  /* load a graphics resource */
extern s32 updateProjectileOffset(s32 work, s32 anim);
extern s32 sub_080BB9C8(void *self);
extern s32 positionAttachedParts(void *self);
extern s32 sub_080BE838(void);  /* load tile set 0x08441630 */
extern s32 startScriptStep(void *, void *, s32);

void sub_080BAE70(void *arg0)
{
    s32 work;
    s32 *stepCallback;

    work = *(s32 *)((s8 *)arg0 + 0x3C);
    updateProjectileOffset(work, work + 0x48);
    sub_080BB9C8(arg0);
    if (*(u8 *)((s8 *)((*(s16 *)((s8 *)arg0 + 0x22) * 2) + arg0) + 0x19) == 0xC) {
        sub_08005E80(0x1AB);
        positionAttachedParts(arg0);
    }
    if (*(u8 *)((s8 *)((*(s16 *)((s8 *)arg0 + 0x22) * 2) + arg0) + 0x19) == 0x3C) {
        sub_08005E80(0x1AD);
        sub_080BE838();
        *(s8 *)((s8 *)((*(s16 *)((s8 *)arg0 + 0x22) * 2) + arg0) + 0x19) = 0;
        stepCallback = &(*(s32 *)0x08671BB0);
        startScriptStep((s8 *)arg0 + 0x18, (s8 *)arg0 + 0x22, *stepCallback);
    }
}
