extern void sub_08005E80(s32);
extern s32 sub_08013B5C(s32, void *);
extern void syncSpriteToWorldPosition(void *, s32);
extern s32 checkActorViewBounds(s32, void *);
extern s32 hitTestEntities(void *);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
extern s32 gScriptEventCallbackTable;
typedef struct
{
  u16 flags;
  u16 status;
  u8 _p1[0x14 - 4];
  u32 callbackTable;
  u8 _p2[0x22 - 0x18];
  s16 stepIndex;
  u32 despawnReason;
  void *contact;
  u8 _p3[0x38 - 0x2C];
  u32 sprite;
  void *actor;
} ScriptObj;

/* Runs one tick of a scripted entity: flags the actor when its state changes,
 * performs a one-time step action, then dispatches the current script step. */
/* Runs one tick of a scripted entity: tests bounds and hits, may trigger a one-shot step action, then runs the script step table. */ void tickScriptedEntityStep(ScriptObj *entity)
{
  void *sprite = (void *) entity->sprite;
  ScriptObj *actor = (ScriptObj *) entity->actor;
  if (checkActorViewBounds((s32) sprite, actor) == 1)
  {
    sub_080C31E0(entity, (s32) entity->despawnReason);
    return;
  }
  if (hitTestEntities(actor->contact) != 0)
  {
    actor->flags = (u16) (1 | actor->flags);
  }
  if (1 & (*((u16 *) (((u8 *) actor->contact) + 0x14))))
  {
    actor->flags = (u16) (1 | actor->flags);
  }
  if (actor->status != 0)
  {
    actor->flags = (u16) (1 | actor->flags);
  }
  if ((1 & actor->flags) && ((*((u8 *) ((((u8 *) entity) + (((s32) entity->stepIndex) * 2)) + 0x1A))) != 1))
  {
    sub_08005E80(0x189);
    *(((u8 *) actor->contact) + 1) = 0;
    *((((u8 *) entity) + (((s32) entity->stepIndex) * 2)) + 0x1B) = 0;
    {
      s32 *fnaddr = &gScriptEventCallbackTable;
      sub_080C31E8(((u8 *) entity) + 0x18, ((u8 *) entity) + 0x22, 1, *fnaddr);
    }
  }
  if (sub_08013B5C((s32) sprite, actor) == 0)
  {
    s32 stepOffset;
    u8 *stepByte;
    u8 stepId;
    u32 callback;
    entity->callbackTable = (u32) 0x0866E634;
    entity->stepIndex = (s16) (((u16) entity->stepIndex) + 1);
    (((u8 *) entity) + (((s32) entity->stepIndex) * 2))[0x19] = (u8) (((((u8 *) entity) + (((s32) entity->stepIndex) * 2))[0x19]) + 1);
    stepOffset = entity->stepIndex * 2;
    stepByte = ((u8 *) entity) + 0x18;
    stepByte = stepByte + stepOffset;
    stepId = *stepByte;
    callback = entity->callbackTable;
    callback = *((u32 *) (callback + (stepId * 4)));
    sub_080C31E0(entity, (s32) callback);
    entity->stepIndex = (s16) (((u16) entity->stepIndex) - 1);
  }
  syncSpriteToWorldPosition(entity, (s32) sprite);
}
