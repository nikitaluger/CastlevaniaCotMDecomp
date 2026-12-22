extern s32 advanceAimMotionSequence(s32, void *, void *, void *);
extern void setPolarOffset(void *, s32, s32);
extern void advanceMotion(void *, s32);
extern void spawnTimedRandomEffect(u8, void *);
extern void invokeScriptStep(void *, void *, s32);

/** Per-frame update for an orbiting projectile: advances its aim animation,
 *  accelerates the orbit speed (capped at 0x30000), converts the angle and
 *  speed into a velocity, integrates its position and spawns its trail effect.
 *  Every 60 frames it rewinds the step counter and advances the action script. */
void updateOrbitingProjectile(void *arg0) {
    u8 *self = arg0;
    s32 sprite = *(s32 *)(self + 0x38);
    u8 *work = *(u8 **)(self + 0x3C);
    u8 *aim;
    s32 *handlerTable;
    advanceAimMotionSequence(sprite, work + 0x34, work, aim = work + 0x48);
    *(s32 *)(aim + 0x18) = *(s32 *)(aim + 0x18) + (0x80 << 4);
    if (*(s32 *)(aim + 0x18) > (0xC0 << 0x0A)) {
        *(s32 *)(aim + 0x18) = 0xC0 << 0x0A;
    }
    setPolarOffset(work, *(s32 *)(aim + 0x14), *(s32 *)(aim + 0x18));
    advanceMotion(work, 0);
    spawnTimedRandomEffect(*(u8 *)(work + (0x91 << 2)), work + 0x68);
    if (*(u8 *)(self + (*(s16 *)(self + 0x22)) * 2 + 0x19) == 0x3C) {
        *(u8 *)(self + (*(s16 *)(self + 0x22)) * 2 + 0x19) = 0;
        handlerTable = (s32 *)0x08671BB0;
        invokeScriptStep(self + 0x18, self + 0x22, *handlerTable);
    }
}
