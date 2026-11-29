extern void sub_08005E80(s32);
extern void playSoundAndLoadTiles(s32, s32, s32);
extern void scanSaveSlotFlags(void *, void *);
extern void sub_0800B9A8(s32, s32, void *);
extern void sub_080103BC(u8);
extern void sub_080C31E4(void *, void *, void *);
struct S_02021E90
{
  u8 _0[0x146C];
  u16 f146C;
};
extern struct S_02021E90 gCameraState;
extern void *gPoseScriptCallbacks;
extern void *gMainObjTimerCallbacks;

/* Entity reaction update: when a global state flag is set, play an effect,
 * spawn the matching graphics, clear the current pose byte and run a script. */
void sub_0800B360(u8 *entity)
{
  u8 *dataPtr;
  dataPtr = *((u8 **) (entity + 0x3C));
  if (gCameraState.f146C & 2)
  {
    sub_08005E80(0x159);
    playSoundAndLoadTiles(0x81DA, 0x270, 0x600);
    *((u8 *) ((entity + ((*((s16 *) (entity + 0x22))) * 2)) + 0x19)) = 0;
    {
      void **fnaddr = &gPoseScriptCallbacks;
      sub_080C31E4(entity + 0x18, entity + 0x22, *fnaddr);
    }
  } else if (gCameraState.f146C & 1) {
    u8 *valuePtr;
    u16 zero = 0;
    sub_08005E80(0x15A);
    valuePtr = entity + 0x50;
    sub_080103BC(*valuePtr);
    sub_0800B9A8((s8) (*valuePtr), 0, dataPtr);
    scanSaveSlotFlags(entity, dataPtr);
    playSoundAndLoadTiles(0x81DC, 0x270, 0x600);
    *((u8 *) ((entity + ((*((s16 *) (entity + 0x22))) * 2)) + 0x19)) = zero;
    {
      void **fnaddr = &gMainObjTimerCallbacks;
      sub_080C31E4(entity + 0x18, entity + 0x22, *fnaddr);
    }
  }
}
