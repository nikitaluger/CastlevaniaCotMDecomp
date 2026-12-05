extern void playSound(s32);
extern s32 updateObjectDisplayState(s32, void *);
extern void syncSpriteToWorldPosition(void *, s32);
extern s32 checkActorViewBounds(s32, void *);
extern s32 hitTestEntities(void *);
extern s32 _call_via_r1(void *, s32);
extern void _call_via_r3(void *, void *, s32, s32);
extern s32 gScriptEventCallbackTable;
extern u32 gStepHandlerTable[];

typedef struct
{
  u16 flags;
  u8 _pad0[0x14 - 2];
  u32 callbackTable;
  u8 _pad1[0x22 - 0x18];
  s16 stepIndex;
  u32 despawnReason;
  void *contact;
  u8 _pad2[0x38 - 0x2C];
  u32 sprite;
  void *actor;
} ScriptObj;

/* One tick of a scripted entity: despawn when out of view, set the contact
 * flag on hit, and when flagged with step byte != 1, play a sound, clear the
 * contact/step bytes, and invoke the script-event callback; otherwise update
 * the display, advance the step, dispatch the current step handler, and
 * resync the sprite to world position. */
void updateScriptedEntityTick(ScriptObj *self)
{
    void *sprite = (void *) self->sprite;
    ScriptObj *actor = (ScriptObj *) self->actor;
    if (checkActorViewBounds((s32) sprite, actor) == 1)
    {
        _call_via_r1(self, (s32) self->despawnReason);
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
    if ((1 & actor->flags) && ((*((u8 *) ((((u8 *) self) + (((s32) self->stepIndex) * 2)) + 0x1A))) != 1))
    {
        playSound(0x189);
        *(((u8 *) actor->contact) + 1) = 0;
        *((((u8 *) self) + (((s32) self->stepIndex) * 2)) + 0x1B) = 0;
        {
            s32 *handlerPtr = &gScriptEventCallbackTable;
            _call_via_r3(((u8 *) self) + 0x18, ((u8 *) self) + 0x22, 1, *handlerPtr);
        }
    }
    if (updateObjectDisplayState((s32) sprite, actor) == 0)
    {
        s32 stepOffset;
        u8 *stepPtr;
        u8 stepId;
        u32 stepHandler;
        self->callbackTable = (u32) gStepHandlerTable;
        self->stepIndex = (s16) (((u16) self->stepIndex) + 1);
        (((u8 *) self) + (((s32) self->stepIndex) * 2))[0x19] = (u8) (((((u8 *) self) + (((s32) self->stepIndex) * 2))[0x19]) + 1);
        stepOffset = self->stepIndex * 2;
        stepPtr = ((u8 *) self) + 0x18;
        stepPtr = stepPtr + stepOffset;
        stepId = *stepPtr;
        stepHandler = self->callbackTable;
        stepHandler = *((u32 *) (stepHandler + (stepId * 4)));
        _call_via_r1(self, (s32) stepHandler);
        self->stepIndex = (s16) (((u16) self->stepIndex) - 1);
    }
    syncSpriteToWorldPosition(self, (s32) sprite);
}
