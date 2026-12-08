s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);
void sub_080A95D4(u8 *self)
{
  u8 *sprite = *((u8 **) (self + 0x38));
  u8 *owner = *((u8 **) (self + 0x3C));
  s32 idx;
  idx = (*((s16 *) (self + 0x22))) * 2;
  if (((*((u8 *) ((((u32) idx) + ((u32) self)) + 0x19))) & 1) == ((*((u8 *) (self + 0x8C))) & 1))
  {
    *((u8 *) (sprite + 0x2A)) |= 0x40;
  }
  else
  {
    *((u8 *) (sprite + 0x2A)) &= 0xBF;
  }
  if (((((u32) ((*((u32 *) (owner + 8))) + 0x001FFFFF)) > 0x023FFFFEu) || ((*((s32 *) (owner + 0xC))) <= (-0x200000))) || ((*((s32 *) (owner + 0xC))) > 0x021FFFFF))
  {
    goto teardown;
  }
  if ((*((u16 *) ((*((u8 **) (owner + 0x28))) + 0x14))) & 1)
  {
    *((u16 *) owner) |= 1;
  }
  if ((*((u16 *) owner)) & 1)
  {
    teardown:
    sub_080C31E0(self, *((void **) (self + 0x24)));

    return;
  }
  if (updateObjectDisplayState(sprite, owner) == 0)
  {
    s32 scriptOff;
    u8 *cmdArray;
    u8 cmdByte;
    *((u32 *) (self + 0x14)) = (float) 0x0866FF78;
    *((u16 *) (self + 0x22)) = (*((u16 *) (self + 0x22))) + 1;
    scriptOff = (*((s16 *) (self + 0x22))) * 2;
    *((u8 *) ((((u32) scriptOff) + ((u32) self)) + 0x19)) = (*((u8 *) ((((u32) scriptOff) + ((u32) self)) + 0x19))) + 1;
    scriptOff = (*((s16 *) (self + 0x22))) * 2;
    cmdArray = self + 0x18;
    cmdArray += scriptOff;
    cmdByte = *cmdArray;
    sub_080C31E0(self, *((void **) ((cmdByte * 4) + (*((u32 *) (self + 0x14))))));
    *((u16 *) (self + 0x22)) = (*((u16 *) (self + 0x22))) - 1;
  }
  syncSpriteToWorldPosition(self, sprite);
}

