void startScriptOnce(void *, s32, s32);
void setFacingDirection(void *, s32);
void advanceObjectFrame(void *, void *);
void invokeScriptStep(void *, void *, s32);

/* Clears a subject flag, syncs a linked partner to the subject's state and
 * facing, then on a late animation frame forces the partner into state 0. */
/**
 * Keeps a linked partner object in sync with its subject: it clears the subject's pending field,
 * advances both objects' frames, and copies the subject's facing to the partner when the subject is
 * active. Late in the animation it forces the partner into state 0 once and moves the script on.
 */
void syncLinkedPartner(u8 *self) {
    u8 *subject = (u8 *)*(u32 *)(self + 0x3C);
    u8 *subjectState = subject + 0x48;
    u8 *partner = (u8 *)*(u32 *)(self + 0x4C);
    u8 partnerState;
    s32 *scriptTable;

    *(u32 *)(subject + 0xD4) = 0;
    advanceObjectFrame(subject, partner);
    if (*(u32 *)(subjectState + 0x64) != 0) {
        setFacingDirection(partner, *(s32 *)(subject + 8));
    }
    if ((u32)*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) > 0x10U) {
        partnerState = *(u8 *)(partner + 0x25);
        if (partnerState == 0) {
            startScriptOnce(partner, 3, 0);
            *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = partnerState;
            scriptTable = (s32 *)0x08671BB0;
            invokeScriptStep(self + 0x18, self + 0x22, *scriptTable);
        }
    }
}
