/* Refreshes an entity's animation and facing, then (when the global mode word
 * is active and the entity is near the player or flagged) clears the script's
 * action byte and advances to step 3. */
struct S_02025FF0
{
  u8 _0x000[0x3C];
  u16 modeWord;
};
extern struct S_02025FF0 gMainWorkspace;
/**
 * Per-frame update for a scripted actor: refreshes its sprite animation and facing, and when the actor
 * is near the player (or flagged) clears the current script step's action byte and dispatches step 3.
 * Returns nothing.
 */
void updateActorScriptAndAnimation(void *actor)
{
  u8 *actorBase = (u8 *) actor;
  s32 stepCallbackTable;
  u8 *sprite = (u8 *) (*((u32 *) (actorBase + 0x38)));
  u8 *scriptState = (u8 *) (*((u32 *) (actorBase + 0x3C)));
  u8 *animState = scriptState + 0x34;
  setObjectAnimation(sprite, animState, 0, 1);
  advanceAnimTrack(sprite, animState);
  setSpriteFacingToTarget(sprite, *((u32 *) (scriptState + 0x08)));
  if ((gMainWorkspace.modeWord != 0) && ((objectWithinFocusRadius(scriptState, 0x600000) != 0) || ((*((u16 *) scriptState)) & 0x02)))
  {
    *((u8 *) ((actorBase + ((*((s16 *) (actorBase + 0x22))) * 2)) + 0x19)) = 0;
    stepCallbackTable = 0x08671BD0;
    sub_080C31E8(actorBase + 0x18, actorBase + 0x22, 3, *((s32 *) stepCallbackTable));
  }
}
