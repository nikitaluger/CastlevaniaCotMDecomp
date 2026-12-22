extern void setAnimationFrame(void *, void *, s32, s32);
extern s32 rollProbability(s32);
extern s32 findFloorOffset(s32, s32, s32);
extern s32 terrainHasSolidFlags(s32);
extern void spawnWorldEffect(s32, s32, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern u8 gMainWorkspace[];
extern u32 gScriptCallbackTable[];
extern u32 gMenuScriptCallback[];
struct ScriptEntity
{
  u8 pad[0x22];
  s16 stepIndex;
  u8 pad2[0x14];
  void *sprite;
  void *work;
};

/**
 * Updates the scripted floor crawler: plays its walk animation, moves it four
 * pixels along the floor every other frame in a randomly chosen direction,
 * turns it around when the next position is a wall or a ledge, and spawns a
 * world effect where it can move. A successful move advances the script step;
 * when neither direction is walkable it ends the script through the menu
 * callback.
 */
void updateFloorCrawler(struct ScriptEntity *entity)
{
  void *sprite;
  u8 *work;
  u8 *motion;
  u8 *animState;
  s32 scratch;
  u32 *callbackTable;
  s32 floorOffset;


  s32 timer;
  u16 tmp16;
  u8 tmp8;
  sprite = entity->sprite;
  work = entity->work;
  animState = work + 0x34;
  motion = work + 0x48;
  setAnimationFrame(sprite, animState, 5, 0);
  {
    u8 *base = gMainWorkspace;
    scratch = ((*((s32 *) (base + 0x189C))) / 2) & 1;
  }
  if (scratch != 0)
  {
    *((u32 *) (motion + 0x00)) = 0x10000;
  }
  else
  {
    *((u32 *) (motion + 0x00)) = scratch;
  }
  timer = (*((u16 *) (motion + 0x12))) - 1;
  *((u16 *) (motion + 0x12)) = timer;
  tmp16 = ((s16) timer) >= 0;
  if (tmp16)
  {
    goto end;
  }
  *((s16 *) (motion + 0x24)) = (rollProbability(0x1388) != 0) ? (-1) : (1);
  {
    u8 *base = gMainWorkspace;
    *((u32 *) (motion + 0x14)) = (*((u32 *) (base + 0x1728))) + ((*((s16 *) (motion + 0x24))) << 22);
    base += 0x172C;
    floorOffset = findFloorOffset(*((s32 *) (motion + 0x14)), *((u32 *) base), 0x11);
    scratch = (*((u32 *) base)) + floorOffset;
    *((u32 *) (motion + 0x18)) = scratch;
  }
  if (floorOffset > 0x00800000)
  {
    goto flip;
  }
  if (terrainHasSolidFlags(*((s32 *) (motion + 0x14))) == 1)
  {
    goto flip;
  }
  if (((*((s32 *) (motion + 0x1C))) - (*((s32 *) (motion + 0x14)))) >= 0)
  {
    if (((*((s32 *) (motion + 0x1C))) - (*((s32 *) (motion + 0x14)))) > 0x00D20000)
    {
      goto flip;
    }
  }
  else
    if (((*((s32 *) (motion + 0x14))) - (*((s32 *) (motion + 0x1C)))) > 0x00D20000)
  {
    goto flip;
  }
  goto success;
  flip:
  *((u16 *) (motion + 0x24)) = -(*((u16 *) (motion + 0x24)));

  {
    u8 *base = gMainWorkspace;
    *((u32 *) (motion + 0x14)) = (*((u32 *) (base + 0x1728))) + ((*((s16 *) (motion + 0x24))) << 22);
    base += 0x172C;
    floorOffset = findFloorOffset(*((s32 *) (motion + 0x14)), *((u32 *) base), 0x11);
    scratch = (*((u32 *) base)) + floorOffset;
    *((u32 *) (motion + 0x18)) = scratch;
  }
  if (floorOffset > 0x00800000)
  {
    goto fail;
  }
  if (terrainHasSolidFlags(*((s32 *) (motion + 0x14))) == 1)
  {
    goto fail;
  }
  if (((*((s32 *) (motion + 0x1C))) - (*((s32 *) (motion + 0x14)))) >= 0)
  {
    if (((*((s32 *) (motion + 0x1C))) - (*((s32 *) (motion + 0x14)))) > 0x00D20000)
    {
      goto fail;
    }
  }
  else
    if (((*((s32 *) (motion + 0x14))) - (*((s32 *) (motion + 0x1C)))) > 0x00D20000)
  {
    goto fail;
  }
  goto success;
  fail:
  tmp16 = 0;
  tmp8 = 0;
  *((u16 *) (motion + 0x0C)) = tmp16;
  *((u8 *) ((u32)(entity->stepIndex << 1) + (u32) entity) + 0x17) = tmp8;

  {
    u32 *fp = gMenuScriptCallback;
    sub_080C31E8(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, 1, fp[0]);
  }
  goto end;
  success:
  spawnWorldEffect(*((s32 *) (motion + 0x14)), *((s32 *) (motion + 0x18)), 0);

  *((u8 *) ((u32)(entity->stepIndex << 1) + (u32) entity) + 0x19) = 0;
  callbackTable = gScriptCallbackTable;
  invokeScriptStep(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, callbackTable[0]);
  end:
  ;
}
