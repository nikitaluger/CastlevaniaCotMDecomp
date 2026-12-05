extern s32 scaleByRandom(s32);
extern void setAnimationFrame(s32, void *, s32, s32);
extern s32 absXFromFocus(s32);
extern s32 absYFromFocus(s32);
extern void sub_080149A4(s32, void *, void *, s32, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern void *gScriptStepCallbacks;
struct Counter { u8 _0[8]; u16 value; };
struct SCounter { u8 _0[8]; s16 value; };
struct Flags { u8 _0[0x6C]; u16 flags; };

/* Advance the actor's sprite and animation countdown; when it expires and
 * both related objects are clear, reroll the countdown and, if the target is
 * near the view, reset its script step and fire the callback. */
void updateActorScriptStep(u8 *actor) {
    void *parent = *(void **)(actor + 0x38);
    void *extra = *(void **)(actor + 0xAC);
    u8 *target = *(u8 **)(actor + 0x3C);
    u8 *targetSub = target + 0x34;
    u8 *targetState = target + 0x48;
    s32 v;
    if (*(u16 *)((u8 *)*(void **)((u8 *)extra + 4) + 6) & 2) {
        sub_080149A4((s32)parent, target, target + 0x52, 0x3C, 0x5A);
    }
    setAnimationFrame((s32)parent, targetSub, 0, 1);
    v = ((struct Counter *)targetState)->value - 1;
    ((struct Counter *)targetState)->value = v;
    if ((v << 0x10) < 0) {
        if ((((struct Flags *)*(void **)(target + 0x48))->flags & 4) == 0 &&
            (((struct Flags *)*(void **)(targetState + 4))->flags & 4) == 0) {
            ((struct Counter *)targetState)->value = scaleByRandom(0x1F) + 0x50;
            if (absXFromFocus(*(s32 *)(target + 8)) <= 0x600000 &&
                absYFromFocus(*(s32 *)(target + 0xC)) <= 0x400000) {
                u8 *q = (u8 *)((u32)(*(s16 *)(actor + 0x22)) * 2 + (u32)actor);
                s32 *g;
                *(u8 *)(q + 0x19) = 0;
                g = (s32 *)0x08671BD0;
                sub_080C31E8(actor + 0x18, actor + 0x22, 1, *g);
                return;
            }
            v = ((struct SCounter *)targetState)->value;
            if (v < 0) v += 3;
            ((struct Counter *)targetState)->value = (u16)(v >> 2);
        }
    }
}
