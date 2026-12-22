struct S_02025FF0 { u8 _0[0x1870]; u32 v; };
extern struct S_02025FF0 gMainWorkspace;

extern void stepAnimationTrack(void *, void *);
extern void *spawnBudgetedEffect(u32, s32);
extern void sub_080C31E0(void *, s32);

/* During the first few script steps, spawn a child object at the part's
 * position and copy the entity's extra byte, step and variant into it. Then
 * tick the animation and, once it ends, dispatch the next script step. */
/**
 * Spawns a child effect at the actor's position during early script steps, copies key state into it,
 * then advances to the next script step when the animation ends.
 */
void updateChildSpawnAnimStep(void *actor)
{
    void *child;
    void *sprite;
    void *body;
    void *animTrack;
    u8 extraByte;
    u8 variantByte;
    u8 scriptPhase;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(void **)((u8 *)actor + 0x3C);
    animTrack = (u8 *)body + 0x34;
    if (*(u8 *)((u8 *)actor + ((s32)*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19) <= 6) {
        child = spawnBudgetedEffect(gMainWorkspace.v, 0x122);
        if (child != 0) {
            *(s32 *)((u8 *)child + 0x5C) = *(s32 *)((u8 *)body + 8);
            *(s32 *)((u8 *)child + 0x6C) = *(s32 *)((u8 *)body + 0xC);
            extraByte = *(u8 *)((u8 *)actor + 0x7C);
            *(u8 *)((u8 *)child + 0x7C) = extraByte;
            scriptPhase = 3 & *(u8 *)((u8 *)actor + ((s32)*(s16 *)((u8 *)actor + 0x22) * 2) + 0x19);
            *(u8 *)((u8 *)child + 0x90) = scriptPhase;
            variantByte = *(u8 *)((u8 *)actor + 0x4C);
            *(u8 *)((u8 *)child + 0x4C) = variantByte;
        }
    }
    stepAnimationTrack(sprite, animTrack);
    if (2 & *(u8 *)animTrack) {
        sub_080C31E0(actor, *(s32 *)((u8 *)actor + 0x24));
    }
}
