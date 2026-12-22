static inline u8 zero_byte(void) { u8 v = 0; return v; }

void sub_08055794(void *arg0)
{
  u8 *actor = arg0;
  void **handlerTable;
  s32 sign;
  void *model = *((void **) (actor + 0x38));
  u8 *sprite = *((u8 **) (actor + 0x3C));
  u8 *timers = sprite + 0x48;

  sign = getSpriteFacingSign(model);
  if (sign < 0) {
    *((s32 *) (sprite + 0x10)) = -0x18000;
  } else {
    *((s32 *) (sprite + 0x10)) = 0x18000;
  }
  *((s32 *) (sprite + 0x14)) = 0;
  sign = 0x18;
  *((u16 *) (timers + 6)) = 0;
  *((u16 *) (timers + 6)) = 40 ^ (*((u16 *) (timers + 6)));
  ((u8 *) (actor + ((*((s16 *) (actor + 0x22))) * 2)))[0x19] = zero_byte();
  handlerTable = (void **) 0x08671BB0;
  invokeScriptStep(actor + sign, actor + 0x22, *handlerTable);
}
