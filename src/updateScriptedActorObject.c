extern void checkActorViewBounds(void *owner, void *work);
extern void applySpritePaletteVariant(void *obj, void *owner);
extern s32 detectActorHit(void *owner, void *work, s32 a);
extern void spawnContactEffectOnHit(void *obj, s32 a);
extern void uploadPendingSpriteGraphic(void *obj, s32 a);
extern void updateActorWorldPosition(void *obj);
extern void playSound(s32 id);
extern s32 updateObjectDisplayState(void *owner, void *work);
extern void sub_080122F8(void *work, void *p);
extern void sub_08059320(void *obj, void *owner);
extern void syncSpriteToWorldPosition(void *obj, void *owner);
extern void stepAnimationTrack(void *owner, void *anim);
extern void _call_via_r1(void *a, void *fn);
extern void _call_via_r3(void *a, void *b, s32 c, void *fn);

/** Updates a scripted actor object: checks bounds/hits, uploads graphics,
 * handles a script-triggered action with sounds and callback dispatch, advances
 * the script state and movement when the display state completes, then syncs
 * the actor's sprite position. */
void updateScriptedActorObject(u8 *actor)
{
  u8 *owner = *((u8 **) (actor + 0x38));
  u8 *state = *((u8 **) (actor + 0x3C));
  u8 *animTrack = state + 0x34;
  u8 *mover = state + 0x48;
  checkActorViewBounds(owner, state);
  applySpritePaletteVariant(actor, owner);
  if (detectActorHit(owner, state, *((s32 *) (state + 0x28))) != 0)
  {
    spawnContactEffectOnHit(actor, *((s32 *) (state + 0x28)));
  }
  uploadPendingSpriteGraphic(actor, *((s32 *) (state + 0x28)));
  if ((*((u16 *) (state + 0))) & 1)
  {
    if ((*((u8 *) ((actor + 0x1A) + ((*((s16 *) (actor + 0x22))) * 2)))) != 1)
    {
      updateActorWorldPosition(actor);
      playSound(0x8C);
      playSound(0x81);
      *((u8 *) ((actor + 0x1B) + ((*((s16 *) (actor + 0x22))) * 2))) = 0;
      {
        void **fn = (void **) 0x08671BDC;
        _call_via_r3(actor + 0x18, actor + 0x22, 1, *fn);
      }
    }
  }
  if (updateObjectDisplayState(owner, state) == 0)
  {
    *((s32 *) (actor + 0x14)) = 0x0866E844;
    *((u16 *) (actor + 0x22)) = (*((u16 *) (actor + 0x22))) + 1;
    *((u8 *) ((actor + 0x19) + ((*((s16 *) (actor + 0x22))) * 2))) = (*((u8 *) ((actor + 0x19) + ((*((s16 *) (actor + 0x22))) * 2)))) + 1;
    {
      s32 scriptOff = (*((s16 *) (actor + 0x22))) * 2;
      u8 *cmdArray = actor + 0x18;
      u8 cmdByte;
      cmdArray += scriptOff;
      cmdByte = *cmdArray;
      _call_via_r1(actor, *((void **) ((*((s32 *) (actor + 0x14))) + (cmdByte * 4))));
    }
    *((u16 *) (actor + 0x22)) = (*((u16 *) (actor + 0x22))) - 1;
    if ((*((u16 *) (actor + 2))) & 0x8000)
    {
      return;
    }
    stepAnimationTrack(owner, animTrack);
    *((s32 *) (mover + 4)) = *((s32 *) (mover + 0));
    sub_080122F8(state, mover + 4);
    if ((*((u16 *) (owner + 2))) & 0x10)
    {
      *((u16 *) (owner + 8)) = (*((s32 *) (mover + 8))) - 0x4000;
    }
    else
    {
      *((u16 *) (owner + 8)) = 0x4000 - (*((s32 *) (mover + 8)));
    }
  }
  sub_08059320(actor, owner);
  syncSpriteToWorldPosition(actor, owner);
}
