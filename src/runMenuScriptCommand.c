extern void sub_08005E80(s32);
extern void sub_08007ED0(void);
extern void sub_08007EF8(void);
extern s16 matchMenuSignature(void *);
extern s32 sub_080C31E8(s32, s32, s32, s32);
extern u8 D_02025368[]; /* gGameStatus: menu/script status block */
extern u8 D_020253F4[]; /* menu result (sprite index from matchMenuSignature) */
extern u8 D_02025FF0[]; /* gMainWorkspace */
extern u8 D_020278D0[]; /* gMenuState */
extern u8 D_08671BD8[]; /* gMenuScriptCallback */

/*
 * Menu script command handler. On confirm (flag at menuState+0x639): plays the
 * confirm sound, clears the status block, copies 8 bytes of menu state,
 * resolves a sprite index, switches to menu state 5 and dispatches menu
 * handler 0x11. On cancel it plays the cancel sound, marks the menu as
 * closing and dispatches handler 0x10.
 */
void runMenuScriptCommand(u8 *arg0)
{
  u8 *script = arg0;
  u8 *statusDataCopy;
  u8 *status = D_02025368;
  u8 *menuState = *((u8 **) (arg0 + 0x3C));
  u8 confirm;
  u8 *sourceByte;
  u8 *scriptBase;
  u8 *scriptIndex;
  u8 *copyDst;
  u8 *statusData;
  u8 *scriptSlot2;
  u8 *copySrc;
  u8 i;
  u8 *scriptSlot;
  u8 zero;
  s16 spriteIndex;
  *((u8 *) ((*((u32 *) (menuState + (0xC6 << 3)))) + 0x40)) = 0;
  confirm = *((u8 *) (menuState + 0x639));
  if (confirm != 0)
  {
    sub_08005E80(0x15C);
    sub_08007ED0();
    statusData = status + 1;
    i = 0;
    sourceByte = script + 0x50;
    scriptBase = script + 0x18;
    statusDataCopy = statusData;
    scriptIndex = script + 0x22;
    copyDst = statusDataCopy;
    copySrc = menuState + 0x600;
    do
    {
      *(copyDst + i) = *(copySrc + i);
      i++;
    }
    while (i <= 7);
    spriteIndex = matchMenuSignature(menuState);
    zero = 0;
    *((s16 *) D_020253F4) = spriteIndex;
    sub_08007EF8();
    D_02025FF0[8] = *sourceByte;
    *((s32 *) D_020278D0) = 5;
    scriptSlot = (u8 *) ((((s32) (*((s16 *) (script + 0x22)))) * 2) + ((u32) script));
    *((u8 *) (scriptSlot + 0x17)) = zero;
    sub_080C31E8((s32) scriptBase, (s32) scriptIndex, 0x11, *((s32 *) D_08671BD8));
  }
  else
  {
    sub_08005E80(0x159);
    *((u8 *) (menuState + 0x635)) = 1;
    scriptSlot2 = (u8 *) ((((s32) (*((s16 *) (script + 0x22)))) * 2) + ((u32) script));
    *((u8 *) (scriptSlot2 + 0x17)) = confirm;
    {
      s32 *pd = (s32 *) D_08671BD8;
      sub_080C31E8((s32) (script + 0x18), (s32) (script + 0x22), 0x10, *pd);
    }
  }
}
