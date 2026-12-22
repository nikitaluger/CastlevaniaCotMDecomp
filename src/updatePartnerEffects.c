extern void playSoundPeriodically(s32, void *, s32);
extern void updateProjectileOffset(void *, void *);
extern void spawnEdgeScatterEffect(s8);
extern void invokeScriptStep(void *, void *, s32);

/* Periodically spawns an effect on the subject, updates its facing, scatters a
 * burst on every 0x10-th animation frame, and fires the effect on frame 0xF0. */
/**
 * Per-frame effect updater for a subject/partner pair: it plays a repeating sound on the subject,
 * updates the subject's facing, scatters a burst from the partner every 0x10 animation frames, and on
 * frame 0xF0 clears the frame marker and advances the script.
 */
void updatePartnerEffects(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *subject = *(u8 **)(self + 0x3C);
    u8 *subjectState = subject + 0x48;
    u8 *partner = *(u8 **)(self + 0x4C);
    playSoundPeriodically(0x1AC, subject + 0xD4, 0x19);
    updateProjectileOffset(subject, subjectState);
    if ((*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) & 0x0F) == 0) {
        spawnEdgeScatterEffect((s8)*(s8 *)(partner + 0x35));
    }
    if (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) == 0xF0) {
        s32 *scriptTable;
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        scriptTable = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *scriptTable);
    }
}
