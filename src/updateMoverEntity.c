extern void sub_08005E80(s32);
extern void stepAnimationTrack(s32, void *);
extern void moveObjectHorizontally(void *, s32, s32);
extern void updateActorWorldPosition(void *);
extern void applySpritePaletteVariant(void *, s32);
extern void sub_08013C8C(void *, void *);
extern s32 checkActorViewBounds(s32, void *);
extern void uploadPendingSpriteGraphic(void *, void *);
extern s32 sub_08014F14(s32, void *, void *, void *);
extern void spawnChildPair(void *, void *, void *, void *, void *);
extern s32 updateEffectObject(s32, void *, void *, void *, void *, void *);
extern void copyParamGroupsFromTable(void *, s32);
extern void _call_via_r1(void *, s32);
extern void _call_via_r3(void *, void *, s32, s32);
extern u32 gMoverScriptStepTable[];

/* Per-frame update for a mover entity: reset the two sub-part states, run the
 * view-bounds and two-entity collision checks (which may advance the script),
 * then refresh the sprite animation. */
void updateMoverEntity(u8 *entity)
{
  u8 *sprite = *((u8 **) (entity + 0x38));
  u8 *motion = *((u8 **) (entity + 0x3C));
  u8 *animState = motion + 0x34;
  u8 *motionExt = motion + 0x48;
  u8 normal = 0;
  u8 translucent;
  u8 *oamParts;
  u8 *partsBase;
  u8 **partPtr;
  s32 i;
  u8 *part;
  s32 res;
  u8 *stateB;
  u8 *stateA;

  oamParts = motion;
  oamParts += 0x50;
  partsBase = motion;
  partsBase += 0x50;
  partPtr = (u8 **) partsBase;
  for (i = 1; i >= 0; i--)
  {
    part = *(partPtr++);
    part[1] = normal;
  }
  if (checkActorViewBounds(sprite, motion) == 1)
  {
    *((u8 *) (*((u32 *) (motionExt + 0x10)) + 1)) = 0;
    return;
  }
  *((u8 *) (*((u32 *) (motionExt + 0x10)) + 1)) = 5;
  applySpritePaletteVariant(entity, sprite);
  res = sub_08014F14(sprite, motion, *((u32 *) (motion + 0x28)), *((u32 *) (motionExt + 0x10)));
  stateA = motion + 0x2C;
  stateB = motionExt + 0x14;
  if (res != 0)
  {
    spawnChildPair(entity, *((u32 *) (motion + 0x28)), *((u32 *) (motionExt + 0x10)), stateA, stateB);
  }
  uploadPendingSpriteGraphic(entity, *((u32 *) (motion + 0x28)));
  uploadPendingSpriteGraphic(entity, *((u32 *) (motionExt + 0x10)));
  uploadPendingSpriteGraphic(entity, *((u32 *) (motionExt + 0x08)));
  uploadPendingSpriteGraphic(entity, *((u32 *) (motionExt + 0x0C)));
  if ((*((u16 *) motion) & 1) != 0)
  {
    u8 *scriptSlot = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
    if (scriptSlot[0x1A] != 2)
    {
      updateActorWorldPosition(entity);
      sub_08005E80(0x8A);
      {
        u8 *scriptSlot2 = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        scriptSlot2[0x1B] = 0;
        {
          u32 *scriptDispatch = (u32 *) 0x08671BDC;
          _call_via_r3(entity + 0x18, entity + 0x22, 2, *scriptDispatch);
        }
      }
    }
  }
  if (updateEffectObject(sprite, motion, *((u32 *) (motion + 0x28)), *((u32 *) (motionExt + 0x10)), stateA, stateB) == 0)
  {
    *((u32 *) (entity + 0x14)) = (u32) gMoverScriptStepTable;
    *((u16 *) (entity + 0x22)) = *((u16 *) (entity + 0x22)) + 1;
    {
      u8 *scriptSlot = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
      scriptSlot[0x19] = scriptSlot[0x19] + 1;
    }
    {
      s32 stepOffset = (*(s16 *)(entity + 0x22)) * 2;
      u8 *scriptBase = entity + 0x18;
      u8 command = *(scriptBase + stepOffset);
      u32 handlerTable = *((u32 *) (entity + 0x14));
      _call_via_r1(entity, *((u32 *)(handlerTable + (command * 4))));
    }
    *((u16 *) (entity + 0x22)) = *((u16 *) (entity + 0x22)) - 1;
    if ((*((u16 *)(entity + 2)) & 0x8000) != 0)
    {
      return;
    }
    stepAnimationTrack(sprite, animState);
    moveObjectHorizontally(motion, 0x200000, 0x200000);
  }
  if ((*((u16 *) motion) & 0x0D) == 0)
  {
    translucent = 1;
    partPtr = (u8 **) oamParts;
    for (i = 1; i >= 0; i--)
    {
      part = *(partPtr++);
      part[1] = translucent;
    }
  }
  copyParamGroupsFromTable(entity, sprite);
  sub_08013C8C(entity, sprite);
}
