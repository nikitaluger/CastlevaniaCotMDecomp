s32 checkActorViewBounds(void *, void *);
void applySpritePaletteVariant(void *, void *);
s32 sub_08013558(void *, void *, void *);
void spawnContactEffectOnHit(void *, void *);
void uploadPendingSpriteGraphic(void *, void *);
void releaseProjectileSlotsStep5(void *);
void updateActorWorldPosition(void *);
void playSound(s32);
void sub_080C31E8(void *, void *, s32, u32);
s32 updateObjectDisplayState(void *, void *);
s32 sub_080C31E0(s32, s32);
void stepAnimationTrack(void *, void *);
void advanceMotion(void *, s32);
void syncSpriteToWorldPosition(void *, void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 sProjectileStep5ScriptStepTable[];
extern u32 gScriptEventCallbackTable[];

/* Projectile update variant that dispatches script step 5: camera culling, hit handling, animation and sprite projection. */
void updateProjectileActorStep5(u8 *actor)
{
  u8 *sprite;
  u8 *projectile;
  u8 *animTrack;
  u8 *extra;
  u8 *coordTable;
  u8 *camIndexPtr;
  u32 tableIndex;
  u32 camOffset;
  u32 viewMode;
  u8 scriptByte;
  u8 *scriptPtr;
  s32 scriptIdx;
  s32 zero;
  sprite = *((u8 **) (actor + 0x38));
  projectile = *((u8 **) (actor + 0x3C));
  animTrack = projectile + 0x34;
  extra = projectile + 0x48;
  if (checkActorViewBounds(sprite, projectile) == 1)
  {
    *((u16 *) (extra + 0x0A)) = 0;
  }
  else
  {
    *((u16 *) (extra + 0x0A)) = 1;
  }
  zero = 0;
  *((u32 *) (extra + 0x00)) = zero;
  viewMode = *((s16 *) (extra + 0x0A));
  if (viewMode == ((unsigned short) 1))
  {
    applySpritePaletteVariant(actor, sprite);
    if (sub_08013558(sprite, projectile, *((void **) (projectile + 0x28))) != 0)
    {
      spawnContactEffectOnHit(actor, *((void **) (projectile + 0x28)));
    }
    uploadPendingSpriteGraphic(actor, *((void **) (projectile + 0x28)));
    viewMode = viewMode & (*((u16 *) projectile));
    if (viewMode && ((*((u8 *) (((((u32) (*((s16 *) (actor + 0x22)))) * 2) + ((u32) actor)) + 0x1A))) != 5))
    {
      u32 *stepTable;
      releaseProjectileSlotsStep5(actor);
      updateActorWorldPosition(actor);
      playSound(0x8A);
      *((u8 *) (((((u32) (*((s16 *) (actor + 0x22)))) * 2) + ((u32) actor)) + 0x1B)) = zero;
      stepTable = gScriptEventCallbackTable;
      sub_080C31E8(actor + 0x18, actor + 0x22, 5, *stepTable);
    }
    if ((*((u16 *) projectile)) & 0x0C)
    {
      releaseProjectileSlotsStep5(actor);
    }
  }
  if (updateObjectDisplayState(sprite, projectile) == 0)
  {
    u8 *scriptState;
    *((u32 *) (actor + 0x14)) = (u32) sProjectileStep5ScriptStepTable;
    *((u16 *) (actor + 0x22)) = (*((u16 *) (actor + 0x22))) + 1;
    scriptState = (u8 *) ((((u32) (*((s16 *) (actor + 0x22)))) * 2) + ((u32) actor));
    *((u8 *) (scriptState + 0x19)) = (*((u8 *) (scriptState + 0x19))) + 1;
    scriptIdx = (*((s16 *) (actor + 0x22))) * 2;
    scriptPtr = actor;
    scriptPtr += 0x18;
    scriptByte = *((u8 *) (((u32) scriptPtr) + ((u32) scriptIdx)));
    sub_080C31E0((s32) actor, *((u32 *) ((*((u32 *) (actor + 0x14))) + (scriptByte * 4))));
    *((u16 *) (actor + 0x22)) = (*((u16 *) (actor + 0x22))) - 1;
    if (((*((u16 *) (actor + 2))) & 0x8000) == 0)
    {
      stepAnimationTrack(sprite, animTrack);
      advanceMotion(projectile, 0);
    }
    else
    {
      return;
    }
  }
  syncSpriteToWorldPosition(actor, sprite);
  {
    s32 worldPos = (*((s32 *) (projectile + 0x0C))) + (*((s32 *) (extra + 0x00)));
    coordTable = gCameraState;
    camIndexPtr = gMainWorkspace;
    camIndexPtr += 0x18A8;
    tableIndex = (((u32) (*camIndexPtr)) + 1) * 0x40;
    coordTable += 0x127C;
    camOffset = *((u32 *) (coordTable + tableIndex));
    *((u32 *) (sprite + 0x18)) = worldPos - ((camOffset + 0xFFFF8000) & 0xFFFF0000);
  }
}
