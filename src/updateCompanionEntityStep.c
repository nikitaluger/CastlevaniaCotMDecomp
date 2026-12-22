/* Update a companion entity: advance its motion, use the script-step flags to set
 * owner animation bits and spawn a one-off effect, mirror state/pan into a global
 * buffer, then examine the current animation frame's command. Command 0x54
 * finalizes the entity (state 3, sound, script restart); otherwise it stays 2. */
s32 callOnMatchingObjects(s32, s32, s32, s32, s32 *);
s32 advanceAnimTrack(u16 *, void *);
s32 moveEntityWithCollision(void *, s32);
s32 spawnJitteredParticles(s32, s32, s32, s32, s32, s32);
s32 setEffectBehavior(s32, s32);
s32 invokeScriptStep(void *, void *, s32);
extern s32 sub_080C0384;
inline s8 *inline_fn(void *arg0) { return (s8 *) arg0; }

/* Updates a companion entity: advances its motion with collision, sets owner animation bits and spawns particles from script-step flags, mirrors volume/pan into the global sound state, then reads the current animation frame's command; command 0x54 finalizes the entity (state 3, sound, script restart), otherwise it stays in state 2. */ void updateCompanionEntityStep(void *entity)
{
  s8 *selfBytes;
  u16 *ownerFlags;
  u8 pan;
  int volume;
  void *companionWork;
  void *companion;
  void *anim;
  s32 posX, posY, cmdId;
  s8 *cmdPtr;
  s32 **cmdTablePtr;
  s32 frameSlot;
  s8 *cmdBase;
  s32 *scriptHandlers;
  ownerFlags = *((u16 **) (inline_fn(entity) + 0x38));
  companion = *((void **) (inline_fn(entity) + 0x3C));
  volume = 0x3F40;
  anim = companion + 0x34;
  if (1)
  {
    companionWork = companion + 0x48;
    moveEntityWithCollision(companion, 0x2D82);
    selfBytes = inline_fn(entity);
    if (!(2 & (*((u8 *) (inline_fn(((*((s16 *) (selfBytes + 0x22))) * 2) + entity) + 0x19)))))
    {
      *ownerFlags = (0xFFF & (*ownerFlags)) | 0xE000;
    }
    if (!(3 & (*((u8 *) (inline_fn(((*((s16 *) (inline_fn(entity) + 0x22))) * 2) + entity) + 0x19)))))
    {
      posX = *((s32 *)(inline_fn(companion)+8));
      posY = (*((s32 *)(inline_fn(companion)+0xC))) + 0xFFE80000;
      spawnJitteredParticles(2, 2, posX, posY, 0x300000, 0x180000);
    }
    *((s16 *) (inline_fn((void *) 0x03000830) + 4)) = volume;
    pan = *((u8 *) (inline_fn(companion) + 0x6B));
    *((s16 *) (inline_fn((void *) 0x03000830) + 6)) = (s16) (pan | ((0x10 - pan) << 8));
    advanceAnimTrack(ownerFlags, anim);
    cmdTablePtr = *(s32 ***)(inline_fn(anim) + 8);
    frameSlot = *((s16 *) (inline_fn(anim) + 0xE)) + *((u8 *) (inline_fn(anim) + 1));
    cmdBase = (s8 *)*cmdTablePtr;
    cmdPtr = (s8 *)(frameSlot * 4);
    cmdPtr = (s8 *)((s32)cmdPtr + (s32)cmdBase);
    cmdPtr -= 4;
    cmdId = *(u16 *)(cmdPtr + 2);
    if (cmdId == 0x54)
    {
      setEffectBehavior(*((s32 *) (inline_fn(companionWork) + 8)), 3);
      callOnMatchingObjects(0, 0x186, 0x18, 0, &sub_080C0384);
      *inline_fn(inline_fn(((*((s16 *) (inline_fn(entity) + 0x22))) * 2) + entity) + 0x19) = 0;
      scriptHandlers = (s32 *)0x08671BB0;
      invokeScriptStep(entity + 0x18, entity + 0x22, *scriptHandlers);
      return;
    }
  }
  setEffectBehavior(*((s32 *) (inline_fn(companionWork) + 8)), 2);
}
