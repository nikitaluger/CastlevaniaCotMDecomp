extern void sub_0800168C(void *, s32, s32, s32);
extern void *sub_0800355C(void);
extern void sub_0801131C(void *, void *, void *);
extern void sub_08011368(void *, void *, s32, s32);
extern s32 sub_08013C2C(void);
extern void sub_08014288(void *, void *, void *);
extern void sub_080C31E0(void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern void sub_08097DC8(void);
struct S_02025FF0
{
  u8 _0[0x18C2];
  u16 w;
};
extern struct S_02025FF0 D_02025FF0;

/* Initializes a sprite and work state for an attack-effect actor, installs its graphics,
 * animation and update handler, then advances one script step and dispatches its handler. */
void initAttackEffectSprite(void *entity)
{
  void *sprite;
  void *state;
  void *stateBase;
  void *animState;
  s32 kindSlot;
  u8 *stepBase;
  void **scriptTable;
  s32 *handlerTable;
  u8 *stepData;
  do { sprite = sub_0800355C(); } while (0);
  if (sprite == NULL)
  {
    sub_080C31E0(entity, *((s32 *) (((char *) entity) + 0x24)));
    return;
  }
  *((void **) (((char *) entity) + 0x38)) = sprite;
  sub_0800168C(entity, 0, 0x48, 0);
  if ((*((void * volatile *) (((char *) entity) + 0x3C))) == 0)
  {
    sub_080C31E0(entity, *((s32 *) (((char *) entity) + 0x24)));
    return;
  }
  *((s32 *) (((char *) sprite) + 0x1C)) = 0x8000000B;
  state = *((void * volatile *) (((char *) entity) + 0x3C));
  stateBase = (char *) state;
  animState = (char *) stateBase + 0x34;
  sub_08014288(entity, state, sub_08097DC8);
  *((s16 *) (((char *) state) + 0x1C)) = 0x44;
  kindSlot = sub_08013C2C();
  *((s16 *) (((char *) state) + 0x22)) = (s16) kindSlot;
  if (((s32) (((u32) kindSlot) << 16)) < 0)
  {
    sub_080C31E0(entity, *((s32 *) (((char *) entity) + 0x24)));
    return;
  }
  kindSlot = *((s16 *) (((char *) state) + 0x22));
  kindSlot <<= 6;
  kindSlot += 0x200;
  kindSlot &= 0xFC0;
  *((u16 *) sprite) = kindSlot;
  *((u16 *) sprite) = kindSlot | D_02025FF0.w;
  sub_0801131C(sprite, animState, (void *) ((((s32) (*((s16 *) (((char *) state) + 0x1C)))) * 0xC) + 0x080CD400));
  sub_08011368(sprite, animState, 9, 0);
  *((u16 *) (((char *) entity) + 0x02)) |= 0x1000;
  {
    u8 *stepPtr;
    stepPtr = (u8 *) ((((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2) + ((u32) entity));
    stepPtr[0x19] = 0;
  }
  scriptTable = (void **) 0x08671BB0;
  stepBase = ((char *) entity) + 0x18;
  invokeScriptStep(stepBase, ((char *) entity) + 0x22, (s32) (*scriptTable));
  {
    u8 *stepPtr;
    stepPtr = (u8 *) ((((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2) + ((u32) entity));
    stepPtr[0x19] = stepPtr[0x19] + 1;
  }
  stepData = stepBase + (((s16) (*((s16 *) (((char *) entity) + 0x22)))) * 2);
  {
    u8 stepByte;
    stepByte = *stepData;
    handlerTable = *((s32 **) (((char *) entity) + 0x14));
    sub_080C31E0(entity, handlerTable[stepByte]);
  }
}
