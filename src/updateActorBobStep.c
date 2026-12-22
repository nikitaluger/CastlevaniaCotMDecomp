extern void playSound(u16 songId);  /* start a song or sound effect by id */
extern s32 updateProjectileOffset(s32 work, s32 anim);
extern s32 updateAttachedObjectPhase(void *self);
extern s32 positionAttachedParts(void *self);
extern s32 loadGfxTileSet(void);  /* load the boss graphics tile set */
extern s32 invokeScriptStep(void *, void *, s32);

/**
 * Per-frame step for an actor that bobs vertically: advances the bob offset,
 * refreshes the attached-object phase and parts, and when the current script
 * command byte reaches 0x0C or 0x3C plays the matching sound (loading the tile
 * set at 0x3C), then resets the byte and runs the next script callback.
 */
void updateActorBobStep(void *actor)
{
    s32 work;
    s32 *stepCallback;

    work = *(s32 *)((s8 *)actor + 0x3C);
    updateProjectileOffset(work, work + 0x48);
    updateAttachedObjectPhase(actor);
    if (*(u8 *)((s8 *)((*(s16 *)((s8 *)actor + 0x22) * 2) + actor) + 0x19) == 0xC) {
        playSound(0x1AB);
        positionAttachedParts(actor);
    }
    if (*(u8 *)((s8 *)((*(s16 *)((s8 *)actor + 0x22) * 2) + actor) + 0x19) == 0x3C) {
        playSound(0x1AD);
        loadGfxTileSet();
        *(s8 *)((s8 *)((*(s16 *)((s8 *)actor + 0x22) * 2) + actor) + 0x19) = 0;
        stepCallback = &(*(s32 *)0x08671BB0);
        invokeScriptStep((s8 *)actor + 0x18, (s8 *)actor + 0x22, *stepCallback);
    }
}
