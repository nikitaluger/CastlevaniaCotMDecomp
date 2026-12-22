extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern void *allocMotionTracker(void);
extern void setAnimationFrame(s32, void *, u16, u8);
extern s32 registerScriptObject(void *, u16);
extern void sub_080C31E0(u8 *, s32);
extern void invokeScriptStep(u8 *, u8 *, s32);
extern void destroyTrackingEffectObject(void);
extern u8 gSpriteAnimDataTable[];
extern u16 D_080CF9CC[];
extern void *gScriptCallbackTable;

struct SpriteKindEntry { u16 baseTile; s16 active; u16 extra; u8 _6[0x14-6]; };
extern struct SpriteKindEntry gSpriteKindTable[];
struct SpriteAttribs { u8 _0; u8 kind; u8 subPriority; u8 shape; u16 baseTile; u16 tile0; u16 tile1; u16 tile2; u16 tile3; u16 extra; u32 object; u16 timer; };
struct Tracker { u8 f0; u8 active; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; u32 owner; u8 _10[8]; };
struct EntityState { u8 _0[4]; u16 f4; u8 _6[2]; u32 x; u32 y; u32 f10; u32 f14; u32 active; s16 animId; u8 _1E[4]; s16 variant; u32 updateCallback; struct SpriteAttribs *attribs; u8 _2C[0x1C]; struct Tracker *tracker; };
struct Entity { u8 _0[0x24]; u32 callback; u8 _28[0x38-0x28]; u8 *object; struct EntityState *state; u8 _40[0xAC-0x40]; u32 *source; };
struct GlobalA { u8 _0[0x18A8]; u8 cameraIndex; u8 _18A9[0x19]; u16 gfxFlag; };
struct GlobalB { u8 _0[0x1278]; u32 coordX; u32 coordY; };
extern struct GlobalA gMainWorkspace;
extern struct GlobalB gCameraState;

/** Constructor for a scripted sprite effect entity. It allocates the sprite
 *  object and its 0x50-byte work state, loads the 0x4E animation graphics and
 *  four attribute tiles, snaps the sprite to a camera-relative screen position,
 *  and creates the motion tracker that follows the source object's position.
 *  On success it registers the object with the script system and runs the
 *  first script step; a failed allocation is handed to sub_080C31E0, which
 *  tears the entity down through its callback. */
void initTrackingEffectObject(struct Entity *entity)
{
  u8 *sprite;
  struct EntityState *state;
  u8 *animData;
  u32 *source;
  s32 animId;
  s32 kindIndex;
  u32 enabled;
  u8 *cameraBase;
  u8 *trackerField;
  void *tracker;
  source = entity->source;
  sprite = allocSpriteObject();
  if (sprite == ((void *) 0))
  {
    goto fail;
  }
  entity->object = sprite;
  allocWorkSlot((u8 *) entity, 0, 0x50, 0);
  state = entity->state;
  if (state == ((void *) 0))
  {
    goto fail;
  }
  animData = ((u8 *) state) + 0x34;
  state->updateCallback = entity->callback;
  entity->callback = (u32) destroyTrackingEffectObject;
  state->animId = 0x4E;
  animId = 0x4E;
  state->active = gSpriteKindTable[animId].active;
  state->x = ((u32) (*((s16 *) ((*((u8 **) (((u8 *) source) + 4))) + 0)))) << 16;
  state->y = ((u32) (*((s16 *) ((*((u8 **) (((u8 *) source) + 4))) + 2)))) << 16;
  kindIndex = findKindIndex(0x4E);
  state->variant = (s16) kindIndex;
  if ((kindIndex << 16) < 0)
  {
    goto fail;
  }
  state->f4 = 0x10;
  initSpriteGraphics(sprite, animData, ((s32) gSpriteAnimDataTable) + (state->animId * 0xC));
  state->attribs = (struct SpriteAttribs *) allocEffectPart();
  if (state->attribs == ((void *) 0))
  {
    goto fail;
  }
  state->attribs->kind = 0;
  state->attribs->subPriority = 8;
  state->attribs->shape = (enabled = 1);
  state->attribs->baseTile = gSpriteKindTable[state->animId].baseTile;
  state->attribs->tile0 = D_080CF9CC[0];
  state->attribs->tile1 = D_080CF9CC[1];
  state->attribs->tile2 = D_080CF9CC[2];
  state->attribs->tile3 = D_080CF9CC[3];
  state->attribs->extra = gSpriteKindTable[state->animId].extra;
  state->attribs->object = (u32) sprite;
  state->attribs->timer = 0;
  {
    u16 *attrWord = (u16 *) sprite;
    u32 attrBits = ((*attrWord) & 0xC00) | ((((*((s16 *) (((u8 *) state) + 0x22))) << 6) + 0x200) | (((*((u16 *) (((u8 *) state) + 0x22))) + 8) << 12));
    *attrWord = attrBits;
    *attrWord = attrBits | gMainWorkspace.gfxFlag;
  }
  *((u32 *) (sprite + 0x1C)) = 0x8000000A;
  cameraBase = (u8 *) (&gCameraState);
  {
    u32 cameraXOff = 0x1278;
    *((u32 *) (sprite + 0x14)) = state->x - (((*((u32 *) ((cameraBase + cameraXOff) + ((gMainWorkspace.cameraIndex + 1) << 6)))) + 0x8000) & 0xFFFF0000);
  }
  {
    u32 cameraYOff = 0x127C;
    *((u32 *) (sprite + 0x18)) = state->y - (((*((u32 *) ((cameraBase + cameraYOff) + ((gMainWorkspace.cameraIndex + 1) << 6)))) + 0xFFFF8000) & 0xFFFF0000);
  }
  trackerField = (u8 *) (&state->tracker);
  tracker = allocMotionTracker();
  state->tracker = (struct Tracker *) tracker;
  if (tracker == ((void *) 0))
  {
    goto fail;
  }
  goto body;
  fail:
  sub_080C31E0((u8 *) entity, entity->callback);

  return;
  body:
  state->tracker->active = 1;

  state->tracker->f2 = 0;
  state->tracker->f4 = *((u16 *) ((*((u8 **) (((u8 *) source) + 4))) + 0));
  state->tracker->f6 = (*((u16 *) ((*((u8 **) (((u8 *) source) + 4))) + 2))) + 1;
  state->tracker->f8 = 4;
  state->tracker->fA = 0x14;
  state->tracker->owner = (u32) entity;
  state->f4 = 0x10;
  do
  {
    if ((*((u16 *) ((*((u8 **) (((u8 *) source) + 4))) + 6))) & 1)
    {
      *((u16 *) (sprite + 2)) |= 0x10;
    }
  }
  while (0);
  if ((((s32) animData) & (~((s32) animData))) != 0)
  {
    animData = 0;
    *((u16 *) (trackerField + 6)) = enabled;
  }
  *((u16 *) (trackerField + 6)) = enabled;
  setAnimationFrame((s32) ((u32) sprite), animData, 0, 0);
  registerScriptObject((void *) entity, 0);
  *((u16 *) (((u8 *) entity) + 2)) |= 0x1000;
  *((u8 *) ((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19)) = 0;
  {
    void **callbackTable = &gScriptCallbackTable;
    u8 *scriptState = ((u8 *) entity) + 0x18;
    invokeScriptStep(scriptState, ((u8 *) entity) + 0x22, (s32) (*callbackTable));
    *((u8 *) ((((u8 *) entity) + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2)) + 0x19)) += 1;
    {
      u8 *scriptOp = scriptState + ((*((s16 *) (((u8 *) entity) + 0x22))) * 2);
      sub_080C31E0((u8 *) entity, (*((s32 **) (((u8 *) entity) + 0x14)))[*scriptOp]);
    }
  }
}
