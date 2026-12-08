extern void checkActorViewBounds(void *owner, void *work);
extern void applySpritePaletteVariant(void *obj, void *owner);
extern s32 detectActorHit(void *owner, void *work, s32 a);
extern void spawnContactEffectOnHit(void *obj, s32 a);
extern void uploadPendingSpriteGraphic(void *obj, s32 a);
extern void updateActorWorldPosition(void *obj);
extern void playSound(s32 id);
extern char updateObjectDisplayState(void *owner, void *work);
extern void sub_080122F8(void *work, void *p);
extern void sub_08059320(void *obj, void *owner);
extern void syncSpriteToWorldPosition(void *obj, void *owner);
extern void stepAnimationTrack(void *owner, void *anim);
extern void _call_via_r1(void *a, void *fn);
extern void _call_via_r3(void *a, void *b, s32 c, void *fn);
void sub_08059100(u8 *obj)
{
  u8 *owner = *((u8 **) (obj + 0x38));
  u8 *work = *((u8 **) (obj + 0x3C));
  u8 *anim = work + 0x34;
  u8 *mover = work + 0x48;
  checkActorViewBounds(owner, work);
  applySpritePaletteVariant(obj, owner);
  if (detectActorHit(owner, work, *((s32 *) (work + 0x28))) != 0)
  {
    spawnContactEffectOnHit(obj, *((s32 *) (work + 0x28)));
  }
  uploadPendingSpriteGraphic(obj, *((s32 *) (work + 0x28)));
  if ((*((u16 *) (work + 0))) & 1)
  {
    if ((*((u8 *) ((obj + 0x1A) + ((*((s16 *) (obj + 0x22))) * 2)))) != 1)
    {
      updateActorWorldPosition(obj);
      playSound(0x8C);
      playSound(0x81);
      *((u8 *) ((obj + 0x1B) + ((*((s16 *) (obj + 0x22))) * 2))) = 0;
      _call_via_r3(obj + 0x18, obj + 0x22, 1, *((void **) 0x08671BDC));
    }
  }
  if (updateObjectDisplayState(owner, work) == 0)
  {
    *((s32 *) (obj + 0x14)) = 0x0866E844;
    *((u16 *) (obj + 0x22)) = (*((u16 *) (obj + 0x22))) + 1;
    *((u8 *) ((obj + 0x19) + ((*((s16 *) (obj + 0x22))) * 2))) = (*((u8 *) ((obj + 0x19) + ((*((s16 *) (obj + 0x22))) * 2)))) + 1;
    {
      u8 *entry = (obj + 0x18) + ((*((s16 *) (obj + 0x22))) * 2);
      _call_via_r1(obj, *((void **) ((*((s32 *) (obj + 0x14))) + ((*entry) * 4))));
    }
    *((u16 *) (obj + 0x22)) = (*((u16 *) (obj + 0x22))) - 1;
    if ((*((u16 *) (obj + 2))) & 0x8000)
    {
      return;
    }
    stepAnimationTrack(owner, anim);
    *((s32 *) (mover + 4)) = *((s32 *) (mover + 0));
    sub_080122F8(work, mover + 4);
    if ((*((u16 *) (owner + 2))) & 0x10)
    {
      *((u16 *) (owner + 8)) = (*((s32 *) (mover + 8))) - 0x4000;
    }
    else
    {
      *((u16 *) (owner + 8)) = 0x4000 - (*((s32 *) (mover + 8)));
    }
  }
  sub_08059320(obj, owner);
  syncSpriteToWorldPosition(obj, owner);
}

