extern s32 isOutsideCameraBounds(s32, s32);
extern void sub_08056DB0(void *, void *, void *, s32);
extern void stepAnimationTimer(void *, void *, void *, s32, s32);
extern void invokeScriptStep(void *, void *, u32);

struct Entry_080CFBF8 { s32 value; u8 _rest[0x20]; };
struct S_080CFBF8 { u8 _pad[0x18]; struct Entry_080CFBF8 entries[1]; };
extern struct S_080CFBF8 D_080CFBF8;

/* Homing projectile update: while it is in view, steer it with the per-state
 * angle table, optionally finish the step and dispatch the next one, then
 * advance its animation sequence. */
/**
 * Steers a homing projectile using a per-state angle table while in view, advances the script when its
 * completion flag is set, then steps its animation timer.
 */
void updateHomingProjectileStep(void *actor) {
    void *sprite;
    void *body;
    void *animTrack;
    void *poseState;
    u32 *scriptCallbacks;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(void **)((u8 *)actor + 0x3C);
    animTrack = (u8 *)body + 0x34;
    poseState = (u8 *)body + 0x48;
    if (isOutsideCameraBounds(*(s32 *)((u8 *)actor + 0x4C), *(s32 *)((u8 *)actor + 0x5C)) != 1) {
        sub_08056DB0(actor, body, poseState, D_080CFBF8.entries[*(u8 *)((u8 *)poseState + 9)].value);
        if (*(u8 *)((u8 *)actor + 0x6C) != 0) {
            *(u32 *)((u8 *)poseState + 0x10) = *(u32 *)((u8 *)body + 0xC);
            *(u8 *)((u8 *)actor + ((s32)*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19) = 0;
            scriptCallbacks = (u32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *scriptCallbacks);
        }
        stepAnimationTimer(sprite, animTrack, poseState, 0xC, 8);
    }
}
