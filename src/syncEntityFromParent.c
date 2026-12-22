/* Copy an entity's body and view state from a parent object, mirror the
 * parent's layer flag onto the view, and when the current entry marks an end
 * case, stop the child and run the next animation command. */
extern void sub_08005E80(u16);
extern void advanceAnimTrack(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;
inline s32 *field0C(u8 *arg0)
{
  return (s32 *) (arg0 + 0x0C);
}

struct H2 { u8 pad[2]; u16 f2; };

/**
 * Copies an entity's body and view state from its parent object, mirrors the parent's layer flag onto
 * the view, and when the current animation entry marks an end case, stops the child and runs the next
 * animation command.
 */
void syncEntityFromParent(void *arg0)
{
  u8 *entity = arg0;
  void *view = *((void **) (entity + 0x38));
  void *body = *((void **) (entity + 0x3C));
  u8 *frameIndexPtr;
  u8 *animBytes = ((u8 *) body) + 0x34;
  void *parentActor = *((void **) (entity + 0x28));
  u8 *parentBody;
  void *parentBodyPtr = *((void **) (((u8 *) parentActor) + 0x3C));
  u32 frame;
  parentBody = (u8 *) parentBodyPtr;
  advanceAnimTrack(view, animBytes);
  *((s32 *) (((u8 *) body) + 0x08)) = *((s32 *) (parentBody + 0x08));
  *field0C((u8 *) body) = *field0C(parentBody);
  {
    void *p = *((void **) (entity + 0x28));
    void *q = *((void **) (((u8 *) p) + 0x38));
    if (0x10 & *((u16 *) (((u8 *) q) + 0x02)))
    {
      ((struct H2 *)view)->f2 |= 0x10;
    }
    else
    {
      *((u16 *) (((u8 *) view) + 0x02)) = 0xFFEF & *((u16 *) (((u8 *) view) + 0x02));
    }
  }
  frameIndexPtr = (u8 *) (((u8 *) animBytes) + 0x01);
  {
    s32 **entryTablePtr = *((s32 ***) (((u8 *) animBytes) + 0x08));
    s16 *animData = (s16 *) animBytes;
    s32 entryIndex = animData[0x07] + (*frameIndexPtr);
    s32 *entryTable = *entryTablePtr;
    u8 *animEntry = (u8 *)((s32)(entryIndex * 4) + (s32)entryTable) - 4;
    if ((*((u16 *) (animEntry + 2))) == 8)
    {
      void *targetActor = *((void **) (((u8 *) body) + 0x28));
      frame = 0;
      *((u8 *) (((u8 *) targetActor) + 0x01)) = 1;
      sub_08005E80(0x17F);
      {
        s16 *animIndex = (s16 *) entity;
        *((u8 *) ((entity + (animIndex[0x11] * 2)) + 0x19)) = frame;
      }
      {
        s32 *animScript = &gScriptCallbackTable;
        invokeScriptStep(entity + 0x18, entity + 0x22, *animScript);
      }
    }
  }
}
