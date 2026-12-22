struct FlagsAt0 { u16 flags; };
extern void sub_080C31E0(void *self, void *cmd);
extern void sub_080C31E8(void *cmdArray, void *pIndex, s32 kind, u32 param);
extern s32 sub_08013B5C(void *actor, void *enemy);
extern void syncSpriteToWorldPosition(void *self, void *actor);
extern u32 gScriptEventCallbackTable[];

/**
 * Runs one step of a scripted actor sequence. It bails out to the actor's cleanup callback when the
 * target leaves the world bounds, propagates target flags into the script event dispatcher, advances
 * to the next script command when the actor is not colliding with the target, and finally syncs the
 * sprite to the actor's world position.
 */
void runScriptedActorStep(u8 *self)
{
  u8 *actor = *((u8 **)(self + 0x38));
  u8 *enemy = *((u8 **)(self + 0x3C));
  u32 *callbackTable;

  if ((u32)(*((s32 *)(enemy + 8)) + 0x001FFFFF) > 0x023FFFFE
      || *((s32 *)(enemy + 0x0C)) <= (s32)0xFFE00000
      || *((s32 *)(enemy + 0x0C)) > 0x021FFFFF)
  {
    sub_080C31E0(self, *((void **)(self + 0x24)));
  }
  else
  {
    if (*((u16 *)(enemy + 2)) != 0)
    {
      ((struct FlagsAt0 *)enemy)->flags |= 1;
    }

    if ((*((u16 *)(*((u8 **)(enemy + 0x28)) + 0x14))) & 1)
    {
      ((struct FlagsAt0 *)enemy)->flags |= 1;
    }

    if ((*((u16 *)enemy)) & 1)
    {
      u8 *stepEntry = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
      if (*((u8 *)(stepEntry + 0x1A)) != 1)
      {
        *((u8 *)(stepEntry + 0x1B)) = 0;
        callbackTable = gScriptEventCallbackTable;
        sub_080C31E8(self + 0x18, self + 0x22, 1, *callbackTable);
      }
    }

    if (sub_08013B5C(actor, enemy) == 0)
    {
      int cmdArrayOffset = 0x18;
      s32 stepIndex;
      s32 stepOffset;
      u8 *stepIndexPtr;
      *((u32 *)(self + 0x14)) = 0x08670470;
      *((u16 *)(self + 0x22)) += 1;
      stepIndexPtr = self + 0x22;
      ((u8 *)(self + ((*((s16 *)stepIndexPtr)) * 2)))[0x19]++;
      stepIndex = *((s16 *)stepIndexPtr);
      stepOffset = stepIndex << 1;
      sub_080C31E0(self, *((void **)(*((u32 *)(self + 0x14)) + ((*((u8 *)((self + cmdArrayOffset) + stepOffset))) * 4))));
      *((u16 *)(self + 0x22)) -= 1;
    }

    syncSpriteToWorldPosition(self, actor);
  }
}
