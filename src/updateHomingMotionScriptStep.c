extern u8 D_08102040[];
extern u16 D_0810205C[];
void sub_080A88C0(void *);
void sub_080A860C(void *, void *);
void sub_080A88EC(void *, void *, void *);
u32 sub_080A89A4(void *);
s32 scaleByRandom(u8);
void sub_080C31E8(void *, void *, u32, u32);
/**
 * Script-step callback for a scripted effect. It advances the effect's wobble phase, integrates its
 * steering motion toward the paired sprite, and once the trigger flag is armed and the step timer
 * expires, picks the next script mode from a shuffle bag of variants and dispatches it to the script
 * handler. It returns early while the effect is not triggered or a script step is still pending.
 */
void updateHomingMotionScriptStep(void *entity)
{
  u32 *sprite = *((u32 **) (((u8 *) entity) + 0x38));
  u8 *scriptState = *((u8 **) (((u8 *) entity) + 0x3C));
  u8 *control = scriptState + 0x48;
  u32 triggerOffset = 0x88;
  u8 started;
  u32 band;
  u8 *choicePtr;
  u8 *usedMaskPtr;
  u8 *choiceTable;
  u32 *menuCallback;
  u32 *stepCallback;
  u32 *menuCallback2;
  sub_080A88C0(control);
  sub_080A860C(entity, control);
  sub_080A88EC(entity, sprite, control);
  if ((*((u8 *) (scriptState + 0x120))) == 0)
  {
    return;
  }
  if ((*((u32 *) (((u8 *) scriptState) - (-(triggerOffset * 2))))) != 0)
  {
    return;
  }
  started = *((u8 *) (scriptState + 0x122));
  if ((started == 0) && ((*(((u8 *) entity) + 0x7C)) != 0))
  {
    *((u8 *) (scriptState + 0x122)) = 1;
    *((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x17) = started;
    menuCallback = (u32 *) 0x08671BD8;
    sub_080C31E8(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, 4, *menuCallback);
    return;
  }
  control[0xD9]--;
  if (control[0xD9] != 0)
  {
    *((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19) = 0;
    stepCallback = (u32 *) 0x08671BD0;
    sub_080C31E8(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, 1, *stepCallback);
    return;
  }
  band = sub_080A89A4(entity);
  switch (band)
  {
    default:
      choicePtr = control + 0xDC;
      usedMaskPtr = control + 0xDD;
      break;

    case 0:
      *(control + 0xDC) = 1;
      choicePtr = control + 0xDC;
      usedMaskPtr = control + 0xDD;
      break;

    case 1:
      choiceTable = D_08102040;
      usedMaskPtr = control + 0xDD;
    {
      u32 randomBase = scaleByRandom(choiceTable[(*usedMaskPtr) * 4]);
      u32 choiceOffset = ((*usedMaskPtr) * 4) + 1;
      u32 choiceAddress = randomBase + choiceOffset;
      u8 choiceValue = *((u8 *) (choiceAddress + ((u32) choiceTable)));
      *(control + 0xDC) = choiceValue;
      choicePtr = (control + 0xDC) + (((u32) choiceValue) * 0);
    }
      break;

    case 2:
      *(control + 0xDC) = (u8) band;
      choicePtr = control + 0xDC;
      ;
      break;

  }

  {
    u32 usedMask = (1 << (*choicePtr)) | (*(control + 0xDD));
    u8 noChoice = 0;
    *(control + 0xDD) = usedMask;
    if ((*(control + 0xDD)) == 7)
    {
      *(control + 0xDD) = noChoice;
    }
    *((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x17) = noChoice;
  }
  menuCallback2 = (u32 *) 0x08671BD8;
  sub_080C31E8(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, D_0810205C[*choicePtr], *menuCallback2);
}
