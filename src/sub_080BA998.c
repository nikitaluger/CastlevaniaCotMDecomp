void updateProjectileOffset(void *, void *); /* tick the multi-part actor's bob timer */
void updateAttachedObjectPhase(void *);         /* update the attached-part animation */
void positionAttachedParts(void *);         /* position the attached parts */
void invokeScriptStep(void *, void *, s32);

/* Attached-walk update: step the actor's bob timer and part animation, move the
 * attached parts at step 0x0C, and at step 0x3C clear the step and advance the
 * script. */
void sub_080BA998(void *arg0) {
    void *work = *(void **)((u8 *)arg0 + 0x3C);
    updateProjectileOffset(work, (u8 *)work + 0x48);
    updateAttachedObjectPhase(arg0);
    if (*(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) == 0x0C)
        positionAttachedParts(arg0);
    if (*(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) == 0x3C) {
        *(u8 *)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2 + 0x19) = 0;
        {
            s32 *scriptTable;
            scriptTable = (s32 *)0x08671BB0;
            invokeScriptStep(arg0 + 0x18, arg0 + 0x22, *scriptTable);
        }
    }
}
