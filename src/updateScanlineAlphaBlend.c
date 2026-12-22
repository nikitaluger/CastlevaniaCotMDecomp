/* Per-scanline alpha-blend ramp: waits for VBlank, sets BLDCNT/BLDALPHA for
 * the current scanline from the eva/evb counters in gCameraState, steps those
 * counters, then reprograms the DISPSTAT VCOUNT compare (current line + 4)
 * for the next scanline. */
void updateScanlineAlphaBlend(void)
{
  u32 nextScanline = (*((vu8 *) 0x04000006)) + 4;
  vu8 *dispstatReg;
  vu8 *dispstatPtr;
  u8 *cameraState;
  int vblankFlag;
  s32 evaHighByte;
  if (nextScanline > 0x9F)
  {
    nextScanline = 0;
  }
  dispstatReg = (vu8 *) 0x04000004;
  vblankFlag = (*dispstatReg) & 2;
  cameraState = (u8 *) 0x02021E90;
  if (vblankFlag == 0)
  {
    u16 vblankMask = 2;
    dispstatPtr = &(*dispstatReg);
    do
    {
    }
    while (((*dispstatPtr) & vblankMask) == 0);
  }
  *((vu16 *) 0x04000050) = 0x142;
  {
    vu16 *bldAlpha = (vu16 *) 0x04000052;
    s32 *pEva = (s32 *) (cameraState + 0x136C);
    s32 eva = *pEva;
    s32 evaShifted = eva << 8;
    s32 *pEvb = (s32 *) (cameraState + 0x1368);
    s32 evb = *pEvb;
    evaHighByte = evaShifted;
    *bldAlpha = (u16) (evaHighByte | evb);
    *pEvb = evb - 1;
    *pEva = eva + 1;
    if ((evb - 1) >= 0)
    {
      *((vu8 *) 0x04000005) = (u8) nextScanline;
    }
  }
}
