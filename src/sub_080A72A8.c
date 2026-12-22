extern s32 spawnAimedProjectile(void *, void *);
extern void sub_08005E80(s32);
extern void invokeScriptStep(void *, void *, s32);

/* Script step: try to fire a projectile at the target; on success play the
 * fire sound and advance to the next command. */
void sub_080A72A8(void *obj) {
    u8 *self = (u8 *)obj;
    u8 *data = *(u8 **)(self + 0x3C);
    if (spawnAimedProjectile(obj, data + 0x48) != 0) {
        s32 *lit;
        sub_08005E80(0x177);
        *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
        lit = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *lit);
    }
}
