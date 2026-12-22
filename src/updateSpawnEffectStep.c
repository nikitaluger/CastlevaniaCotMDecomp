extern void setObjectAnimation(s32, void *, u16, u8);
extern void advanceAnimTrack(s32, void *);
extern void assignRandomSpawnCoordinate(void *, void *);
extern void setTrackAnimFrame(s32, void *, u16, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
/* Advance the spawn effect's step counter, perturb its world Y on selected
 * frames, then advance the animation and randomise a child part's position;
 * when that part reaches its final frame, clear the entity flag and start
 * the next script step. */
void updateSpawnEffectStep(u8 *entity)
{
    s32 sprite = *(s32 *)(entity + 0x38);
    u8 *effectWork = *(u8 **)(entity + 0x3C);
    u8 *animTrack = effectWork + 0x34;
    u8 *parts = effectWork + 0x48;
    s32 step = *(u8 *)(effectWork + 0x84) + 1;

    *(u8 *)(effectWork + 0x84) = step;
    switch (step & 0x1f) {
    case 7:
    case 0x1f:
        *(s32 *)(effectWork + 0xc) -= 0x20000;
        break;
    case 0xf:
    case 0x17:
        *(s32 *)(effectWork + 0xc) += 0x20000;
        break;
    }

    setObjectAnimation(sprite, animTrack, 0x14, 0);
    advanceAnimTrack(sprite, animTrack);
    assignRandomSpawnCoordinate(*(void **)(parts + 0x20), parts + 0x14);
    if (*(u8 *)(parts + 0x14) == 4) {
        setTrackAnimFrame(sprite, animTrack, 0x14, 0xFFFF0000, 0);
        *(u8 *)(entity + (*(s16 *)(entity + 0x22) * 2) + 0x19) = 0;
        {
            s32 *lit = (s32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
            invokeScriptStep(entity + 0x18, entity + 0x22, *lit);
        }
    }
}
