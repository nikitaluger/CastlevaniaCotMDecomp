extern void setObjectAnimation(void *, void *, s32, s32);
extern void updateAnimationMotion(void *, void *, void *, void *);
extern s32 spawnFacingProjectile(void *, void *, s32, s32, s32, s32);
extern void sub_080A2D80(s32, s32, s32);
extern s32 sub_080A2D8C(s32, s32);
extern void sub_080C31E8(void *, void *, s32, s32);
inline static u32 addIndex(u32 index, u32 base)
{
  return index + base;
}

/**
 * Updates entity animation-driven state: reads table entry, spawns/projectile/effect actions for
 * specific cases, then may advance script state.
 */
void HandleEntityAnimStateUpdate(void *entity)
{
  u8 *self = (u8 *) entity;
  void *spriteObj = *((void **) (self + 0x38));
  u8 *extraData;
  u8 *work = *((u8 **) (self + 0x3C));
  u8 *animInfo = work + 0x34;
  u32 temp_r6;
  s32 var_r2;
  u8 *new_var;
  s32 var_r0;
  u32 f;
  extraData = work + 0x48;
  updateAnimationMotion(spriteObj, work, animInfo, extraData);
  {
    u32 *tablep = *((u32 **) (animInfo + 8));
    u32 index = (u32) ((*((s16 *) (animInfo + 0xE))) + animInfo[1]);
    u32 table = *tablep;
    u8 *entry = (u8 *) addIndex(index * 4, table);
    entry -= 4;
    temp_r6 = *((u16 *) (entry + 2));
  }
  if ((*((u16 *) (extraData + 0x14))) != temp_r6)
  {
    new_var = extraData;
    switch (temp_r6)
    {
      case 9:
        f = (*((u16 *) (((u8 *) spriteObj) + 2))) & 0x10;
        var_r2 = 0x100000;
        if (f)
      {
        var_r2 = 0xFFF00000;
      }
        var_r0 = spawnFacingProjectile(entity, spriteObj, 0, (*((s32 *) (work + 8))) + var_r2, (*((s32 *) (work + 0xC))) + 0xFFD00000, 0);
        *((s32 *) (new_var + 0xC)) = var_r0;
        break;

      case 11:
        f = (*((u16 *) (((u8 *) spriteObj) + 2))) & 0x10;
        var_r2 = 0xFFF00000;
        if (f)
      {
        var_r2 = 0x100000;
      }
        sub_080A2D80(*((s32 *) (extraData + 0xC)), (*((s32 *) (work + 8))) + var_r2, (*((s32 *) (work + 0xC))) + 0xFFD00000);
        break;

      case 12:
        sub_080A2D8C(*((s32 *) (new_var + 0xC)), 1);
        *((s32 *) (new_var + 0xC)) = 0;
        break;

    }

    *((u16 *) (new_var + 0x14)) = temp_r6;
  }
  if (work[0x34] & 2)
  {
    s32 temp_r2 = *((s32 *) (work + 8));
    if ((*((u16 *) (((u8 *) spriteObj) + 2))) & 0x10)
    {
      *((s32 *) (work + 8)) = temp_r2 + 0x120000;
    }
    else
    {
      *((s32 *) (work + 8)) = temp_r2 + 0xFFEE0000;
    }
    setObjectAnimation(spriteObj, animInfo, 0, 0);
    self[((*((s16 *) (self + 0x22))) * 2) + 0x19] = 0;
    {
      s32 *fp = (s32 *) 0x08671BD0;
      sub_080C31E8(self + 0x18, self + 0x22, 4, *fp);
    }
  }
}
