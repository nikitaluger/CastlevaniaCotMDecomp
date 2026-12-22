struct S_02025FF0
{
  u8 _[0x1728];
  u32 f1728;
  u32 f172C;
};
extern struct S_02025FF0 gMainWorkspace;
s32 getAngleFromDelta(s32, s32);
void setPolarOffset(void *, s32, s32);
s32 signOf(s32);
void invokeScriptStep(void *, void *, s32);
/* Aim an effect toward a target position and dispatch the next script step. */ void aimEffectTowardTarget(void *self)
{
  s32 angle;
s32 __repair_phase_new_var;
  void *animCtrl;
  void *body;
  u8 *render;
  s32 targetY;
  
  animCtrl = *((void **) (((u8 *) self) + 0x38));
  body = *((void **) (((u8 *) self) + 0x3C));
  render = ((u8 *) body) + 0x48;
  if (signOf(*((s32 *) (((u8 *) body) + 8))) > 0)
  {
    targetY = gMainWorkspace.f1728 + 0xFFE00000;
  }
  else
  {
    targetY = gMainWorkspace.f1728 + (0x80 << 14);
  }
  angle = getAngleFromDelta(gMainWorkspace.f172C - (*((s32 *) (((u8 *) body) + 0xC))), targetY - (*((s32 *) (((u8 *) body) + 8))));
  setPolarOffset(body, ((0x80 << 5) + angle) & (0xF0 << 8), 0x80 << 8);
  *((u16 *) (((u8 *) render) + 6)) = 0x96;
  angle = signOf(*((s32 *) (((u8 *) body) + 8)));
  *((u16 *) (((u8 *) animCtrl) + 2)) = (angle > 0) ? ((*((u16 *) (((u8 *) animCtrl) + 2))) | 0x10) : ((*((u16 *) (((u8 *) animCtrl) + 2))) & 0xFFEF);
  __repair_phase_new_var = (*((s16 *) (((u8 *) self) + 0x22))) * 2;
  *((u8 *) ((__repair_phase_new_var + (int)self) + 0x19)) = 0;
  {
    s32 *lit = (s32 *) 0x08671BB0;
    invokeScriptStep(((u8 *) self) + 0x18, ((u8 *) self) + 0x22, *lit);
 do { } while (0);
  }
}
