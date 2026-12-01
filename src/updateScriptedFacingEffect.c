/* Update a scripted effect: seed its random horizontal motion, run its
 * animation and script step, then handle the finish branch with a facing-
 * dependent speed and a follow-up script. */
extern void setAnimationFrame(void *, void *, s32, s32);
extern void setRandomMotionOffsets(void *, void *);
extern s32 getSpriteFacingSign(void *);
extern void sub_080269D4(void *, s32);
extern void sub_080C31E0(s32, s32);
extern void sub_080C31E8(void *, void *, s32, void *);
extern void *gScriptStepCallbacks;
struct S_02025FF0
{
  u8 _0[0x189C];
  u32 v;
};
extern struct S_02025FF0 gMainWorkspace;
/* Update a scripted effect: seed random horizontal motion, advance its script step, and on completion apply a facing-dependent speed before starting the follow-up script. */ void updateScriptedFacingEffect(void *arg0)
{
  void *sprite = *((void **) (((u8 *) arg0) + 0x38));
  u8 *fxState = *((u8 **) (((u8 *) arg0) + 0x3C));
  u8 *anim = fxState + 0x34;
  u8 *effectState = fxState + 0x48;
  u8 *scriptBase;
  u8 randomFlag;
  s32 facing;
  *((u32 *) (fxState + 0x14)) = 0;
  *((u32 *) (fxState + 0x10)) = 0;
  randomFlag = anim[1];
  if (randomFlag == 1)
  {
    u32 rand = gMainWorkspace.v;
    do
    {
      *((u32 *) (effectState + 0x14)) = ((((s32) (rand + (rand >> 31))) >> 1) & randomFlag) ? (0x80 << 9) : 0;
    }
    while (0);
  }
  setAnimationFrame(sprite, anim, 5, 0);
  *((u32 *) (((u8 *) arg0) + 0x14)) = 0x0866D998;
  *((u16 *) (((u8 *) arg0) + 0x22)) = (*((u16 *) (((u8 *) arg0) + 0x22))) + 1;
  (((u8 *) arg0) + ((*((s16 *) (((u8 *) arg0) + 0x22))) * 2))[0x19]++;
  {
    s32 stepIndex = (*((s16 *) (((u8 *) arg0) + 0x22))) * 2;
    u8 *stepPtr;
    scriptBase = ((u8 *) ((0, arg0))) + 0x18;
    stepPtr = scriptBase + stepIndex;
    {
      u8 opcode = *stepPtr;
      sub_080C31E0((s32) arg0, *((s32 *) (((u8 *) (*((u32 *) (((u8 *) arg0) + 0x14)))) + (opcode * 4))));
    }
  }
  *((u16 *) (((u8 *) arg0) + 0x22)) = (*((u16 *) (((u8 *) arg0) + 0x22))) - 1;
  if (anim[0] & 2)
  {
    setRandomMotionOffsets(effectState + 8, effectState + 0x0C);
    facing = getSpriteFacingSign(sprite);
    {
      u32 speed = 0xE0 << 8;
      if (facing < 0)
      {
        speed = 0xA0 << 8;
      }
      *((u32 *) (effectState + 0x38)) = speed;
    }
    sub_080269D4(arg0, 0x1C);
    (((*((s16 *) (((u8 *) arg0) + 0x22))) * 2) + ((u8 *) arg0))[0x19] = 0;
    {
      void **scriptTable = &gScriptStepCallbacks;
      sub_080C31E8(((u8 *) arg0) + 0x18, ((u8 *) arg0) + 0x22, 4, *scriptTable);
    }
    *((u16 *) (effectState + 0x1E)) = 0;
  }
}
