extern u8 gGameStatus[];
extern u16 D_080D0014[];
extern void sub_0805D92C(s32, s32, u16);
extern void spawnEffectAt(s32, s32, u16);
extern void sub_080C31E0(void *, s32);
/**
 * Spawns an entity's contact effect pair at its position: reads an effect type from the attached
 * parameter block, remaps it when the game state matches a listed type, spawns both effects, tags the
 * attached state and invokes the entity's callback.
 */
void spawnEntityContactEffects(u8 *arg0)
{
  u8 *gameStatus = gGameStatus;
  u8 *attached = *((u8 **) (arg0 + 0xAC));
  u8 *position = *((u8 **) (arg0 + 0x3C));
  u16 *params = (u16 *) (*((u8 **) (attached + 4)));
  u32 effectType = params[3];
  u16 typeId = (u16) effectType;
  u32 flagBit = 4;
  if (typeId <= 4)
  {
    u8 *counterPtr = gameStatus + 0x2D8;
    u8 counter = *counterPtr;
 do { if (counter != 0) { u16 listedType = D_080D0014[counter - 1]; if (typeId == listedType) { s16 sceneId = *((s16 *) (gameStatus + 0x8C)); if ((sceneId != 1) || ((*((u16 *) counterPtr)) != 1)) { effectType = 6; } } } } while (0);
  }
  sub_0805D92C(*((s32 *) position), *((s32 *) (position + 4)), effectType);
  *((u16 *) attached) = flagBit | *((u16 *) attached);
  spawnEffectAt(*((s32 *) position), *((s32 *) (position + 4)), 0xD);
  sub_080C31E0(arg0, *((s32 *) (arg0 + 0x24)));
if ((((s32)typeId & ~(s32)typeId) != 0)) { typeId = 0; }
}
