extern u8 gMainWorkspace[];
struct MainWorkspace1870 { u8 _0[0x1870]; u32 slot; };
extern u8 gScriptCallbackTable[];
extern void *spawnBudgetedEffect(void *, s32);
extern s32 getSpriteFacingSign(u8 *);
extern void invokeScriptStep(void *, void *, s32);

typedef struct { unsigned char pad_0[76]; unsigned short field_4C; unsigned char pad_4E[6]; unsigned short field_54; unsigned char pad_56[6]; int field_5C; unsigned char pad_60[12]; unsigned int field_6C; } __repair_record_effect;
typedef struct Rec_sub_0804D618_state {
    u8 pad0[0x4];
    u16 m4;
} Rec_sub_0804D618_state;
inline static void *spawnBudgetedEffect_2(int a1, void *a0)
{
  return spawnBudgetedEffect(a0, a1);
}

void sub_0804D618(void *obj)
{
  u8 *sprite;
  s32 x_3;
  u8 *work;
  u8 *anim;
  Rec_sub_0804D618_state *state;
  s32 x_2;
  void *effect;
  short x;
  s32 __repair_phase_x;
  s32 scratch;
  sprite = *((u8 **) (((u8 *) obj) + 0x38));
  work = *((u8 **) (((u8 *) obj) + 0x3C));
  anim = work + 0x34;
  state = work + 0x48;
  if (!(anim[0] & 2))
  {
    return;
  }
  effect = spawnBudgetedEffect_2(0x13B, (void *) ((struct MainWorkspace1870 *) gMainWorkspace)->slot);
  if (effect != 0)
  {
    if (getSpriteFacingSign(sprite) > 0)
    {
      scratch = (*((s32 *) (work + 0x08))) + (((*((s32 *) (work + 0x08))) < 0) ? (0xFFFF) : (0));
      __repair_phase_x = scratch >> 16;
      __repair_phase_x += 0x0C;
      ((__repair_record_effect *) effect)->field_4C = __repair_phase_x;
      ((__repair_record_effect *) effect)->field_5C = 0x18000;
    }
    else
    {
      x_3 = *((s32 *) (work + 0x08));
      if (x_3 < 0)
      {
        x_3 += 0xFFFF;
      }
      x = x_3 >> 16;
      x -= 0x0C;
      ((__repair_record_effect *) effect)->field_4C = x;
      ((__repair_record_effect *) effect)->field_5C = -0x18000;
    }
    x_2 = *((s32 *) (work + 0x0C));
    if (x_2 < 0)
    {
      x_2 += 0xFFFF;
    }
    x = x_2 >> 16;
    x -= 0x0A;
    ((__repair_record_effect *) effect)->field_54 = x;
    ((__repair_record_effect *) effect)->field_6C = 0;
  }
  state->m4 = 0x3C;
  *((u8 *) ((((u8 *) obj) + ((*((s16 *) (((u8 *) obj) + 0x22))) * 2)) + 0x19)) = 0;
  ((void (*)(void *, void *)) (*((void **) gScriptCallbackTable)))(((u8 *) obj) + 0x18, ((u8 *) obj) + 0x22);
}
