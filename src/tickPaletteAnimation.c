extern s32 updateAnimationRange(s32, s32);
extern void sub_080C31E0(void *, s32);

struct S_02025368_CADC { u8 _0[0x3CF]; u8 v3CF; };
extern struct S_02025368_CADC gGameStatus;

struct S_02025FF0_CADC {
    u8 _0[0x1848];
    u32 v1848;
    u8 _1[0x18C5 - 0x184C];
    u8 v18C5;
    u8 v18C6;
};
extern struct S_02025FF0_CADC gMainWorkspace;

/* Copies a 64-byte palette block from 0x050001E0 to 0x050002C0 over DMA. If
 * the slot-15 animation clamped, it marks a byte in gGameStatus with 3, clears
 * two flag fields in gMainWorkspace and aborts the object's current script. */
/**
 * Advances animation slot 15 and DMA-copies a 16-color palette block inside palette RAM. When the
 * animation clamps, it sets a game-status byte to 3, clears the workspace display flags and invokes
 * the entity's pending callback, aborting its current script.
 */
void tickPaletteAnimation(void *arg0) {
    u8 *entity = (u8 *)arg0;
    struct S_02025368_CADC *gameStatus = &gGameStatus;
    s32 animResult;
    vu32 *dmaReg;
    u32 paletteSrc;

    animResult = updateAnimationRange(0xF, 0xF);
    dmaReg = (vu32 *)0x040000D4;
    paletteSrc = 0x050001E0;
    dmaReg[0] = paletteSrc;
    dmaReg[1] = paletteSrc + 0xE0;
    dmaReg[2] = 0x80000010;
    (void)dmaReg[2];
    if (animResult != 0) {
        u8 *statusFlag = (u8 *)gameStatus + 0x3CF;
        u8 zeroByte = 0;
        *statusFlag = 3;
        gMainWorkspace.v1848 &= 0xB241FFFF;
        gMainWorkspace.v18C6 = zeroByte;
        gMainWorkspace.v18C5 = zeroByte;
        sub_080C31E0(entity, *(s32 *)(entity + 0x24));
    }
}
