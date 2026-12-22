extern void *sub_0800355C();
extern void sub_0800168C(u8 *, s32);
extern s16 sub_08013C2C(s32);
extern void sub_0801131C(u8 *, u8 *, u32);
extern void *sub_08016190();
extern s32 sub_08005820(s32);
extern void sub_08011368(u8 *, u8 *, s32, s32);
extern void sub_08016664(u8 *, s32);
extern void sub_080C31E0(void *, void *);
extern void sub_080C31E4(void *, void *, void *);
extern void sub_08058458(void *);
void sub_08057C40(u8 *arg0)
{
  u32 *tblPtr;
  u8 *mgr;
  u8 *child;
  u8 *c34;
  u16 z;
  u8 *tbl;
  u8 *tbl_b1;
  u8 *pair;
  u8 *pair_entry;
  s16 v22;
  void *sub;
  s32 mask;
  s32 sep_mask;
s32 __repair_phase_mask;
  u32 blend;
  u8 *r4b;
  
  u8 *p;
  u8 *p_b1;
  u8 idx;
  
  tblPtr = *((u32 **) (arg0 + 0xAC));
  mgr = sub_0800355C();
  do { if ((((mgr == NULL) || ((*((u32 *) (arg0 + 0x38)) = (u32) mgr, sub_0800168C(arg0, 0), child = *((u8 **) (arg0 + 0x3C)), child == NULL))) || ((c34 = child + 0x34, *((u32 *) (child + 0x24)) = *((u32 *) (arg0 + 0x24)), *((u32 *) (arg0 + 0x24)) = (u32) sub_08058458, z = 0, *((s16 *) (child + 0x1C)) = 0x32, tbl = (u8 *) 0x080CB2B8, *((s32 *) (child + 0x18)) = *((s16 *) ((tbl + (0xFA << 2)) + 2)), pair_entry = (u8 *) (*((u32 *) ((u32 *) (((s8 *) tblPtr) + 4)))), *((s32 *) (child + 8)) = (*((s16 *) pair_entry)) << 16, *((s32 *) (child + 0xC)) = (*((s16 *) (pair_entry + 2))) << 16, v22 = sub_08013C2C(0x32), *((s16 *) (child + 0x22)) = v22, ((s32) (v22 << 16)) < 0))) || ((sub_0801131C(mgr, c34, ((u32) ((*((s16 *) (child + 0x1C))) * 0xC)) + 0x080CD400), sub = sub_08016190(), *((u32 *) (child + 0x28)) = (u32) sub, sub == NULL)))
  {
    sub_080C31E0(arg0, *((u32 *) (arg0 + 0x24)));
    return;
  } } while (0);
  *((u8 *) (sub + 1)) = 0;
  *((u8 *) ((*((u32 *) (child + 0x28))) + 2)) = 8;
  *((u8 *) ((*((u32 *) (child + 0x28))) + 3)) = 1;
  *((u16 *) ((*((u32 *) (child + 0x28))) + 4)) = *((u16 *) (tbl + ((*((s16 *) (child + 0x1C))) * 0x14)));
 do { *((u16 *) ((*((u32 *) (child + 0x28))) + 6)) = *((u16 *) 0x080CFD58); *((u16 *) ((*((u32 *) (child + 0x28))) + 8)) = *((u16 *) (0x080CFD58 + 2)); *((u16 *) ((*((u32 *) (child + 0x28))) + 0xA)) = *((u16 *) (0x080CFD58 + 4)); *((u16 *) ((*((u32 *) (child + 0x28))) + 0xC)) = *((u16 *) (0x080CFD58 + 6)); *((u16 *) ((*((u32 *) (child + 0x28))) + 0xE)) = *((u16 *) ((tbl + ((*((s16 *) (child + 0x1C))) * 0x14)) + 4)); *((u32 *) ((*((u32 *) (child + 0x28))) + 0x10)) = (u32) mgr; *((u16 *) ((*((u32 *) (child + 0x28))) + 0x14)) = z; mask = (0xC0 << 4) & (*((u16 *) mgr)); blend = (((*((s16 *) (child + 0x22))) << 6) + 0x200) | (((*((u16 *) (child + 0x22))) + 8) << 12); sep_mask = blend | mask; mask = sep_mask; *((u16 *) mgr) = mask; do { tbl_b1 = (u8 *) 0x02025FF0; } while (0); do { do { mask |= *((u16 *) (tbl_b1 + 0x18C2)); } while (0); } while (0); *((u16 *) mgr) = mask; *((u32 *) (mgr + 0x1C)) = 0x8000000A; pair = (void *) (*((s32 *) (child + 8))); *((u32 *) (mgr + 0x14)) = (u32) pair - (((*((u32 *) ((0x02021E90 + 0x1278) + (((*((u8 *) (tbl_b1 + 0x18A8))) + 1) << 6)))) + 0x8000) & 0xFFFF0000); __repair_phase_mask = ((((*((u32 *) ((0x02021E90 + 0x127C) + (((*((u8 *) (tbl_b1 + 0x18A8))) + 1) << 6)))) + 0xFFFF8000) & 0xFFFF0000) + 0x10000); *((u32 *) (mgr + 0x18)) = (*((s32 *) (child + 0xC))) - __repair_phase_mask; r4b = child + 0x48; *((s16 *) (child + 0x48)) = sub_08005820(0x79) + 0x78; *((u16 *) (r4b + 2)) = z; *((u16 *) (r4b + 4)) = z; *((u16 *) (r4b + 6)) = 4; } while (0);
  *((u32 *) (r4b + 8)) = *((u32 *) (child + 8));
  if ((*((s32 *) (child + 8))) > (*((s32 *) 0x0202773C)))
  {
    blend = 0xFFFFE000;
  }
  else
  {
    blend = 0x2000;
  }
  *((s32 *) (child + 0x10)) = blend;
  *((u16 *) (child + 4)) = 0x90 << 1;
  sub_08011368(mgr, c34, 0, 1);
  sub_08016664(arg0, 0);
  *((u16 *) (arg0 + 2)) |= 0x1000;
  p = (void *) ((((*((s16 *) (arg0 + 0x22))) * 2)) + (s32) arg0);
  *((u8 *) (p + 0x19)) = 0;
  mgr = (void *) ((0x18) + (s32) arg0);
  sub_080C31E4(mgr, arg0 + 0x22, *((u32 *) 0x08671BB0));
  p_b1 = (void *) ((((*((s16 *) (arg0 + 0x22))) * 2)) + (s32) arg0);
  (*((u8 *) (p_b1 + 0x19)))++;
  idx = *((u8 *) (mgr + (((*((s16 *) (arg0 + 0x22))) << 1))));
  sub_080C31E0(arg0, *((u32 *) ((*((u32 *) (arg0 + 0x14))) + (idx * 4))));
}
