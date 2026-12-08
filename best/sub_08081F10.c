struct S_02025FF0
{
  u8 _[0x18C2];
  u16 w;
};
extern struct S_02025FF0 gMainWorkspace;
struct S_03000830
{
  u8 _[6];
  u16 f;
};
s32 sub_0800168C(void *, s32, s32, s32);
void *sub_0800355C(void);
void sub_0806D2D0(void *);
void sub_080C31E0(void *, s32);
void sub_080C31E4(void *, void *, s32);
void sub_08081F10(void *actor)
{
  void *childActor;
  u8 zero;
  u16 spriteFlags;
  if (sub_0800168C(actor, 0, 0x68, 3) == 0)
  {
    sub_080C31E0(actor, *((s32 *) (((u8 *) actor) + 0x24)));
    return;
  }
  childActor = sub_0800355C();
  if (childActor == NULL)
  {
    sub_0806D2D0(actor);
    return;
  }
  *((void **) (((u8 *) actor) + 0x38)) = childActor;
  *((s32 *) (((u8 *) childActor) + 0x1C)) = 0x80000004;
  spriteFlags = (u16) (0x400 | (*((u16 *) (((u8 *) childActor) + 2))));
 do { *((u16 *) (((u8 *) childActor) + 2)) = spriteFlags; zero = 0; *((u16 *) childActor) = gMainWorkspace.w; ((struct S_03000830 *) 0x03000830)->f = 0x1000; } while (0);
  *((u8 *) ((((u8 *) actor) + ((*((s16 *) (((u8 *) actor) + 0x22))) * 2)) + 0x19)) = zero;
  {
    s32 *paramPtr = (s32 *) 0x08671BB0;
    sub_080C31E4(actor + 0x18, actor + 0x22, *paramPtr);
  }
  {
    u8 *slotPtr = (u8 *) ((((u32) (*((s16 *) (((u8 *) actor) + 0x22)))) * 2) + ((u32) actor));
    slotPtr[0x19] = (u8) (slotPtr[0x19] + 1);
  }
  {
    s32 cmdOffset = (*((s16 *) (((u8 *) actor) + 0x22))) * 2;
    u8 *cmdArray = ((u8 *) actor) + 0x18;
    u8 cmdIndex = *(cmdArray + cmdOffset);
    u8 **cmdTable = *((u8 **) (((u8 *) actor) + 0x14));
    sub_080C31E0(actor, (s32) cmdTable[cmdIndex]);
  }
}
