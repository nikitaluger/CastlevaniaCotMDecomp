s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);
struct SprA95 { u8 pad[0x2A]; u8 f2A; };
struct OwnA95 { u16 flags; };
/**
 * Runs one script step of a scripted actor: shows or hides the actor's sprite from the step's parity
 * byte, tears the actor down when it leaves the map or has been hit, and otherwise advances the script
 * and dispatches the step's command handler from the actor command table before syncing the sprite to
 * the actor's world position.
 */
void runScriptedActorStepAlt(u8 *script)
{
  u8 *sprite = *((u8 **) (script + 0x38));
  u8 *actor = *((u8 **) (script + 0x3C));
  s32 scriptIndex;
  scriptIndex = (*((s16 *) (script + 0x22))) * 2;
  if (((*((u8 *) ((((u32) scriptIndex) + ((u32) script)) + 0x19))) & 1) == ((*((u8 *) (script + 0x8C))) & 1))
  {
    ((struct SprA95 *) sprite)->f2A |= 0x40;
  }
  else
  {
    ((struct SprA95 *) sprite)->f2A &= 0xBF;
  }
  if (((((u32) ((*((u32 *) (actor + 8))) + 0x001FFFFF)) > 0x023FFFFEu) || ((*((s32 *) (actor + 0xC))) <= (-0x200000))) || ((*((s32 *) (actor + 0xC))) > 0x021FFFFF))
  {
    goto teardown;
  }
  if ((*((u16 *) ((*((u8 **) (actor + 0x28))) + 0x14))) & 1)
  {
    ((struct OwnA95 *) actor)->flags |= 1;
  }
  if ((((struct OwnA95 *) actor)->flags) & 1)
  {
    teardown:
    sub_080C31E0(script, *((void **) (script + 0x24)));

    return;
  }
  if (updateObjectDisplayState(sprite, actor) == 0)
  {
    s32 scriptOffset;
    u8 *commandPtr;
    u8 commandIndex;
    *((u32 *) (script + 0x14)) = 0x08670078;
    *((u16 *) (script + 0x22)) = (*((u16 *) (script + 0x22))) + 1;
    scriptOffset = (*((s16 *) (script + 0x22))) * 2;
    *((u8 *) ((((u32) scriptOffset) + ((u32) script)) + 0x19)) = (*((u8 *) ((((u32) scriptOffset) + ((u32) script)) + 0x19))) + 1;
    scriptOffset = (*((s16 *) (script + 0x22))) * 2;
    commandPtr = script + 0x18;
    commandPtr += scriptOffset;
    commandIndex = *commandPtr;
    sub_080C31E0(script, *((void **) ((commandIndex * 4) + (*((u32 *) (script + 0x14))))));
    *((u16 *) (script + 0x22)) = (*((u16 *) (script + 0x22))) - 1;
  }
  syncSpriteToWorldPosition(script, sprite);
}
