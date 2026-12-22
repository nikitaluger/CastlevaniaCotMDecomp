extern void stepDelayTimer(void *, u16 *);
extern u16 getTileTerrainB(s32, s32, s32);
extern void cullOffscreenEntity(void *, u16 *);
extern s32 checkGlobalStateChange(void *, u16 *, void *);
extern void setSpriteScreenPosition(u16 *, void *);
extern void setDirectionVector(void *, u8);
extern void turnHeadingToward(void *, s32, s32, void *);
extern void *spawnEffectAt(s32, s32, u16);
extern void _call_via_r1(void *, s32);
extern u8 gTilemapPages[];
extern u8 gMainWorkspace[];
/**
 * Advances one moving actor: turns its heading toward the next path point, moves it by heading and
 * speed, and resolves terrain collision (spawning a hit effect when blocked). Also steps the actor's
 * script delay timer, updates its sprite position, and culls it once it leaves the screen.
 */
void stepActorMotion(u8 *entity)
{
  u8 *entitySelf;
  u8 *actorBase;
  u8 *actor;
  u8 *actorRef;
  u16 *spritePos;
  s32 moveTimer;
  s32 moveTimerNext;
  s32 stepX;
  s32 stepY;
  s32 posX;
  s32 posY;
  s32 delta;
  u16 terrain;
  u8 *workspace;
  u8 *pathNode;
  u8 *actorData;
  entitySelf = entity;
  actorData = *((u8 **) (entitySelf + 0x6C));
  actorBase = actorData;
  actor = actorBase + 4;
  spritePos = *((u16 **) (((u8 *) entity) + 0x38));
  actorRef = actor;
  if (checkGlobalStateChange(entity, spritePos, actorRef) != 0)
  {
    return;
  }
  moveTimer = *((s32 *) (actorRef + 0x48));
  if ((moveTimer <= 0xFF) && ((*((u8 *) ((*((u8 **) (actorRef + 0x4C))) + 1))) != (*((u8 *) (actorRef + 0x50)))))
  {
    *((s32 *) (actorRef + 0x48)) = moveTimer + 0x100;
  }
  moveTimerNext = *((s32 *) (actor + 0x48));
  /*__repair_loop_weight*/do { moveTimerNext++; } while (0);
  *((s32 *) (actor + 0x48)) = moveTimerNext;
  if (moveTimerNext <= 0xFF)
  {
    pathNode = *((u8 **) (actor + 0x4C));
    turnHeadingToward(actorRef, *((s32 *) (pathNode + 0xC)), *((s32 *) (pathNode + 0x10)), actor + 0x40);
  }
  setDirectionVector(actorRef, *((u8 *) (actor + 0x44)));
  stepX = (*((s32 *) (actorRef + 8))) * ((*((s32 *) (actor + 0x40))) >> 8);
  if (stepX < 0)
  {
    do { stepX += 0xFF; } while (0);
  }
  stepX >>= 8;
  posX = (*((s32 *) (actorRef + 0))) + stepX;
  *((s32 *) (actorRef + 0)) = posX;
  stepY = (*((s32 *) (actorRef + 0xC))) * ((*((s32 *) (actor + 0x40))) >> 8);
  if (stepY < 0)
  {
    do { stepY += 0xFF; } while (0);
  }
  stepY >>= 8;
  posY = (*((s32 *) (actorRef + 4))) + stepY;
  *((s32 *) (actorRef + 4)) = posY;
  if (((((*((u16 *) ((*((u8 **) (actor + 0x2C))) + 0x14))) & 1) != 0) && (((*((u16 *) ((*((u8 **) (actor + 0x2C))) + 0x14))) & 2) == 0)) || ((workspace = gMainWorkspace, terrain = (u16) getTileTerrainB(((*((u8 *) (workspace + 0x18A8))) << 6) + ((s32) gTilemapPages), posX, posY), terrain != 0)))
  {
    spawnEffectAt(*((s32 *) (actorRef + 0)), *((s32 *) (actorRef + 4)), 0);
    goto cleanup;
  }
  *((u16 *) ((*((u8 **) (actor + 0x2C))) + 0x14)) = terrain;
  *spritePos = *((u16 *) (workspace + 0x18C2));
  stepDelayTimer(actor + 0x1C, spritePos);
  setSpriteScreenPosition(spritePos, actorRef);
  if (((*((u8 *) (workspace + 0x173A))) == 0x1C) || (((*((u8 *) (workspace + 0x14ED))) == 0) && ((*((u32 *) (workspace + 0x10))) != 0)))
  {
 do { cleanup: _call_via_r1(entity, *((s32 *) (((u8 *) entity) + 0x24))); } while (0);
    return;
  }
  cullOffscreenEntity(entity, spritePos);
}
