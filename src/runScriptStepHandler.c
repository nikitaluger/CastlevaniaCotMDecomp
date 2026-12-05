s32 divideInt(s32, s32);
s32 sub_080C31E0(void *, s32);
void syncSpriteToWorldPosition(void *, void *);

/* Script-step handler: dispatch the current step's callback, advance the
 * script byte, steer the entity toward its target with a scaled speed, and
 * store the resulting heading in the work object. */
/* Script-step handler: dispatch the current step's callback, advance the script byte, steer the entity toward its target with a scaled speed, and store the resulting heading in the work object. */ void runScriptStepHandler(void *script)
{
  unsigned short unusedWord;
  s32 *speedPtr;
  void *work;
  int stride;
  void *entity;
  s32 heading;
  s32 *speedParam;
  int workOffset;
  int stepDataOffset;
  int nextAction;
  s32 handlerIndex;
  s32 *callbackTable;
  workOffset = 0x38;
  work = *((void **) (((u8 *) script) + workOffset));
  entity = *((void **) (((u8 *) script) + 0x3C));
  ;
  *((s32 *) (((u8 *) script) + 0x14)) = 0x08670218;
  stride = 2;
  *((u16 *) (((u8 *) script) + 0x22)) = (*((u16 *) (((u8 *) script) + 0x22))) + 1;
  stepDataOffset = 0x18;
  nextAction = (*((((u8 *) script) + (((s16) (*((s16 *) (((u8 *) script) + 0x22)))) * 2)) + 0x19)) + 1;
  *((((u8 *) script) + (((s16) (*((s16 *) (((u8 *) script) + 0x22)))) * stride)) + 0x19) = nextAction;
  handlerIndex = *((u8 *) ((((s16) (*((s16 *) (((u8 *) script) + 0x22)))) * stride) + (((u8 *) script) + stepDataOffset)));
  speedParam = (s32 *) (((u8 *) script) + 0x4C);
  sub_080C31E0(script, *((s32 *) (((u8 *) (*((s32 *) (((u8 *) script) + 0x14)))) + (handlerIndex * 4))));
  *((u16 *) (((u8 *) script) + 0x22)) = (*((u16 *) (((u8 *) script) + 0x22))) - 1;
  speedPtr = speedParam;
  callbackTable = (s32 *) 0x08671BFC;
  *((s32 *) (((u8 *) entity) + 0x08)) = (*speedPtr) + (((*((s32 *) (script + 0x6C))) >> 8) * (sub_080C31E0((*((void **) (((u8 *) script) + 0x7C))) + 0x4000, *callbackTable) >> 8));
  *((s32 *) (((u8 *) entity) + 0x0C)) = (*((s32 *) (((u8 *) script) + 0x5C))) + (((*((s32 *) (((u8 *) script) + 0x6C))) >> 8) * (sub_080C31E0(*((void **) (((u8 *) script) + 0x7C)), *callbackTable) >> 8));
  heading = divideInt(0x50000000, *((s32 *) (((u8 *) script) + 0x6C)));
  *((u16 *) (((u8 *) work) + 0x06)) = (*((u16 *) (((u8 *) work) + 0x04)) = heading);
  syncSpriteToWorldPosition(script, work);
}
