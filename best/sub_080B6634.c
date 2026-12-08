extern void sub_080C31E0(void *self, void *cmd);
extern void sub_080C31E8(void *cmdArray, void *pIndex, s32 kind, u32 param);
extern s32 sub_08013B5C(void *actor, void *enemy);
extern void syncSpriteToWorldPosition(void *self, void *actor);
extern u32 gScriptEventCallbackTable[];

void sub_080B6634(u8 *self)
{
  u8 *actor = *((u8 **)(self + 0x38));
  u8 *enemy = *((u8 **)(self + 0x3C));
  u32 *cmdParam;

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
      *((u16 *)enemy) |= 1;
    }

    if ((*((u16 *)(*((u8 **)(enemy + 0x28)) + 0x14))) & 1)
    {
      *((u16 *)enemy) |= 1;
    }

    if ((*((u16 *)enemy)) & 1)
    {
      u8 *p = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
      if (*((u8 *)(p + 0x1A)) != 1)
      {
        *((u8 *)(p + 0x1B)) = 0;
        cmdParam = gScriptEventCallbackTable;
        sub_080C31E8(self + 0x18, self + 0x22, 1, *cmdParam);
      }
    }

    if (sub_08013B5C(actor, enemy) == 0)
    {
      int cmdArrayOff = 0x18;
      s32 scriptIdx;
      s32 cmdOffset;
      u8 *pScriptIndex;
      *((u32 *)(self + 0x14)) = 0x08670470;
      *((u16 *)(self + 0x22)) += 1;
      pScriptIndex = self + 0x22;
      ((u8 *)(self + ((*((s16 *)pScriptIndex)) * 2)))[0x19]++;
      scriptIdx = *((s16 *)pScriptIndex);
      cmdOffset = scriptIdx << 1;
      sub_080C31E0(self, *((void **)(*((u32 *)(self + 0x14)) + ((*((u8 *)((self + cmdArrayOff) + cmdOffset))) * 4))));
      *((u16 *)(self + 0x22)) -= 1;
    }

    syncSpriteToWorldPosition(self, actor);
  }
}
