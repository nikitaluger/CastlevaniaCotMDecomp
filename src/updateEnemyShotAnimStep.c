s32 stepAnimationTrack(s32, void *);
s32 setAnimationFrameAndRecord(s32, void *, void *, u16);
s32 spawnDirectionalProjectileEffect(void *, s32, void *);
extern void invokeScriptStep(void *, void *, s32);

extern u16 D_080CF478[];
extern s32 gScriptCallbackTable[];

/* Tick this enemy's animation; once it finishes, select the next shot animation
 * from the variant table, raise the part a pixel, optionally spawn a projectile
 * for non-default variants, then clear this script step and dispatch the next. */
/**
 * Ticks an enemy shot animation; when it finishes, selects the next shot animation by variant, raises
 * the body, optionally spawns a side projectile, and advances the script.
 */
void updateEnemyShotAnimStep(void *actor)
{
    s32 sprite = *(s32 *)((u8 *)actor + 0x38);
    void *body = *(void **)((u8 *)actor + 0x3C);
    void *animTrack = (u8 *)body + 0x34;
    void *poseState = (u8 *)body + 0x48;

    stepAnimationTrack(sprite, animTrack);

    if (*(u8 *)animTrack & 0x02) {
        u32 animTable = (u32)D_080CF478;
        u8 variant = *(u8 *)((u8 *)actor + 0x4C);
        u16 shotAnim = *(u16 *)(animTable + variant * 2);
        setAnimationFrameAndRecord(sprite, animTrack, poseState, shotAnim);
        *(s32 *)((u8 *)body + 0x0C) += 0x10000;
        if (*(volatile u8 *)((u8 *)actor + 0x4C) != 0) {
            spawnDirectionalProjectileEffect(actor, sprite, body);
        }
        {
            s32 scriptStep = *(s16 *)((u8 *)actor + 0x22);
            *((u8 *)actor + scriptStep * 2 + 0x19) = 0;
        }
        {
            s32 *scriptCallbacks = (s32 *)0x08671BB0;
            invokeScriptStep((u8 *)actor + 0x18, (u8 *)actor + 0x22, *scriptCallbacks);
        }
    }
}
