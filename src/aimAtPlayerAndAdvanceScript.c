struct GlobalState {
    u8 pad[0x174C];
    s32 playerX;
    s32 playerY;
};
extern struct GlobalState gMainWorkspace;
extern void stepAnimationTrack(void *, void *);
extern s32 getAngleFromDelta(s32, s32);
extern void setPolarOffset(void *, s32, s32);
extern void invokeScriptStep(void *, void *, s32);

/* Advances the actor's animation; when its current script action is 8, aims
 * the work state toward the player at fixed speed, stores a mirrored heading
 * for the child it spawns, clears the action byte and advances the script. */
/**
 * Per-frame update of an actor that owns a sprite and a work state: advances the animation track, and
 * when the current script action is 8, turns the work state toward the player at a fixed speed, stores
 * the mirrored heading for the child it spawns, clears the action byte and advances the script.
 */
void aimAtPlayerAndAdvanceScript(void *entityPtr)
{
    s32 aimAngle;
    u8 *actor = (u8 *) entityPtr;
    u8 *workState;
    s32 heading;
    u8 *entity = actor;
    void *sprite = *((void **) (actor + 0x38));
    workState = *((u8 **) (actor + 0x3C));
    stepAnimationTrack(sprite, workState + 0x34);
    if (*((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19)) == 8)
    {
        aimAngle = getAngleFromDelta(gMainWorkspace.playerY - (*((s32 *) (workState + 0x0C))), gMainWorkspace.playerX - (*((s32 *) (workState + 0x08))));
        heading = aimAngle;
        setPolarOffset(workState, heading, 0x30000);
        heading = heading + 0x8000;
        heading = heading & 0xFFFF;
        *((s32 *) (actor + 0x6C)) = 0xC000 - heading;
        *((u8 *) ((actor + ((*((s16 *) (actor + 0x22))) * 2)) + 0x19)) = 0;
        {
            u32 base = (u32) 0x08671BB0;
            invokeScriptStep(actor + 0x18, actor + 0x22, *((s32 *) base));
        }
    }
}
