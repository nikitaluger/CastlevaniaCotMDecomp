extern struct ScriptedEffectWorkspace gMainWorkspace;
extern struct ScriptedEffectScroll gCameraState;
extern void *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern void installUpdateHandler(void *, void *, void *);
extern s32 findKindIndex(void);
extern void initSpriteGraphics(void *, void *, s32);
extern void setAnimationFrame(void *, void *, s32, s32);
extern void *allocEffectPart(void);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern void updateActorEffectSubObject(void);
extern void setSpriteFlipForDirection(u8 *, s32);
extern void uploadObjPaletteBlock(s32, s32, s32, s32);
void sub_0809E6F4(struct ScriptedEffectEntity *actor)
{
  struct ScriptedEffectEntity *a = actor;
  struct ScriptedEffectWork *work;
  u8 *sprite;
  s16 step;
  u8 command;
  u32 radiusA;
  do
  {
    do
    {
      do
      {
        do
        {
          sprite = a->sprite;
        }
        while (0);
      }
      while (0);
    }
    while (0);
  }
  while (0);
  work = a->work;
  if (a->variant == 0)
  {
    goto skip_palette;
  }
  step = a->scriptStep;
  if (((command = *((u8 *) (((((u32) step) * 2) + ((u32) a)) + 0x19))) & 2) != 0)
  {
    uploadObjPaletteBlock(1, 0x083CEA8C, 2, 1);
  }
  else
  {
    uploadObjPaletteBlock(1, 0x083CEAEC, 2, 1);
  }
  skip_palette:
  work->worldX = a->worldX;

  do
  {
    work->worldY = a->worldY;
    radiusA = *((u32 *) (((u8 *) a) + 0x6C));
    work->radiusA = radiusA;
    setSpriteFlipForDirection(sprite, radiusA);
  }
  while (0);
  switch (a->variant)
  {
    case 0:
      work->state = 0x03000830;
 do { work->radiusB = 0x00000808; work->updateCb = 0x02021E90; *((u32 *) (((u8 *) work) + 0x1C)) = 0x02025FF0; break; } while (0);

    case 1:
      work->state = 0x000018A8;
      do
    {
      *((u32 *) (((u8 *) work) + 0x1C)) = 0x0000127C; work->radiusB = 0x00001278;
      work->updateCb = 0xFFFF0000;
      break;
    }
    while (0);

    default:
      work->radiusB = 0x03000830;
      work->updateCb = 0x00000808;
      *((u32 *) (((u8 *) work) + 0x1C)) = 0x02021E90;
      work->state = 0xFFFF8000;
      break;

  }

}
