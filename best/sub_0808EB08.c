extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_0808F040(s32);
extern u8 *allocMotionTracker(void);
extern u8 *allocEffectPart(void);
extern s32 _call_via_r1(s32, s32);
extern s32 startScriptStep(s32, s32, s32);
extern void sub_0808EE90(void);
extern void sub_0808EEC9(void);
struct WS_FIELDS { u8 _0[0x18A8]; u8 roomIdx; u8 _pad[0x19]; u16 flags; };
extern struct WS_FIELDS gMainWorkspace;
struct CamEntry { s32 x; s32 y; u8 _pad[0x38]; };
struct CS_1278 { u8 _0[0x1278]; struct CamEntry cams[1]; };
extern struct CS_1278 gCameraState;
extern u32 D_0866F8E4[];
extern u16 D_08100330[];
extern s32 gScriptCmdCallbackTable;
struct __rows_D_08100330_2 { struct { u16 m0; } e[1]; };
void sub_0808EB08(u8 *entity)
{
    u16 __repair_narrow_0;
int __repair_constant = 8;

  u32 *__base_D_0866F8E4;
  u8 *source;
  u8 *sprite;
  u8 *work;
  u8 *stateTail;
  s16 *params;
  s16 *params_1;
  u32 xAdj;
  u32 yAdj;
  u32 idx;
  u32 __repair_phase_idx;
  s32 slot_1;
  s32 slot_2;
  s32 slot_3;
  u8 command;
  s32 *callbacks;
  s32 zero;
  struct WS_FIELDS *wsPtr;
  struct CS_1278 *camPtr;
  u8 *flagPtr;

  source = *((u8 **) (entity + 0xAC));
  sprite = allocSpriteObject();
  if (sprite == 0)
  {
    goto fail;
  }
  *((u32 *) (entity + 0x38)) = (u32) sprite;
  allocWorkSlot(entity, 0, 0x44, 0);
  work = *((u8 **) (entity + 0x3C));
  if (work == 0)
  {
    goto fail;
  }
  *((u32 *) (work + 0x24)) = *((u32 *) (entity + 0x24));
  *((u32 *) (entity + 0x24)) = (u32) sub_0808EE90;
  params_1 = *((s16 **) (source + 4));
  wsPtr = &gMainWorkspace;
  *((u32 *) (work + 8)) = (u32) (((s32) params_1[0]) << 16);
  *((u32 *) (work + 0xC)) = (u32) (((s32) params_1[1]) << 16);
  flagPtr = (u8 *) wsPtr;
  flagPtr += 0x18C2;
  {
    u16 flags = *((u16 *) sprite);
    slot_1 = *((u16 *) flagPtr); flags |= slot_1;
    zero = 0;
    *((u16 *) sprite) = flags;
  }
  *((u32 *) (sprite + 0x1C)) = 0x8000000C;
  idx = wsPtr->roomIdx;
  camPtr = &gCameraState;
  xAdj = camPtr->cams[idx + 1].x;
  *((u32 *) (sprite + 0x14)) = (*((u32 *) (work + 8))) - ((xAdj + 0x8000) & 0xFFFF0000);
  __repair_phase_idx = wsPtr->roomIdx;
  yAdj = camPtr->cams[__repair_phase_idx + 1].y;
  *((u32 *) (sprite + 0x18)) = (*((u32 *) (work + 0xC))) - ((yAdj + 0xFFFF8000) & 0xFFFF0000);
  stateTail = work + 0x34;
  {
    s32 check = sub_0808F040(*((s32 *) (sprite + 0x18)));
    *((u32 *) (work + 0x34)) = (u32) check;
    if (check < 0) goto fail;
  }
  *((u32 *) (stateTail + 4)) = (u32) allocMotionTracker();
  if ((*((u32 *) (stateTail + 4))) == 0)
  {
    goto fail;
  }
  *((u8 *) ((*((u8 * volatile *) (stateTail + 4))) + 1)) = 7;
  __repair_narrow_0 = (u16) zero;
  params = *((s16 **) (source + 4));
  *((u16 *) ((*((u8 * volatile *) (stateTail + 4))) + 2)) = __repair_narrow_0;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 4))) + 4)) = (u16) params[0];
  *((u16 *) ((*((u8 * volatile *) (stateTail + 4))) + 6)) = (u16) (params[1] - 0xF);
  *((u16 *) ((*((u8 * volatile *) (stateTail + 4))) + 8)) = 0x10;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 4))) + 0xA)) = 0x10;
  *((u32 *) ((*((u8 * volatile *) (stateTail + 4))) + 0xC)) = (u32) entity;
  *((u32 *) (stateTail + 8)) = (u32) allocEffectPart();
  if ((*((u32 *) (stateTail + 8))) == 0)
  {
    goto fail;
  }
  goto main;
  fail:
  _call_via_r1((s32) entity, *((u32 *) (entity + 0x24)));

  return;
  main:
  *((u8 *) ((*((u8 **) (stateTail + 8))) + 1)) = (u8) zero;

  *((u8 *) ((*((u8 **) (stateTail + 8))) + 2)) = __repair_constant;
  *((u8 *) ((*((u8 * volatile *) (stateTail + 8))) + 3)) = 1;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 8))) + 4)) = 0x30;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 8))) + 6)) = 0xB;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 8))) + 8)) = __repair_constant;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 8))) + 0xA)) = 0xFFFF;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 8))) + 0xC)) = 0xFFF0;
  *((u16 *) ((*((u8 * volatile *) (stateTail + 8))) + 0xE)) = 0x64;
  *((u32 *) ((*((u8 **) (stateTail + 8))) + 0x10)) = (u32) sprite;
  *((u16 *) ((*((u8 **) (stateTail + 8))) + 0x14)) = (u16) zero;
  *((u16 *) (stateTail + 0xC)) = (u16) zero;
  *((u16 *) (work + 4)) = 0x10;
  {
    s32 check_a = *((s32 *) (work + 0x34));
    s32 check_b = *((s32 *) (work + 0x34));
    __base_D_0866F8E4 = D_0866F8E4;
    *((u32 *) (stateTail + 0x24)) = *((u32 *) (__base_D_0866F8E4 + check_a * 4));
    *((u16 *) (sprite + 0x28)) = ((struct __rows_D_08100330_2 *) D_08100330)->e[check_b].m0;
  }
  *((u32 *) (entity + 0x9C)) = (u32) sub_0808EEC9;
  *((u16 *) (entity + 2)) |= 0x1000;
  slot_1 = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (slot_1 * 2))) = 0;
  callbacks = &gScriptCmdCallbackTable;
  startScriptStep((s32) (entity + 0x18), (s32) (entity + 0x22), *callbacks);
  slot_2 = *((s16 *) (entity + 0x22));
  *((u8 *) ((entity + 0x19) + (slot_2 * 2))) += 1;
  slot_3 = *((s16 *) (entity + 0x22));
  command = *((u8 *) ((entity + 0x18) + (slot_3 * 2)));
  _call_via_r1((s32) entity, *((u32 *) ((*((u32 *) (entity + 0x14))) + (command * 4))));
}
