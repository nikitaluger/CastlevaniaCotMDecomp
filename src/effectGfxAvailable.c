struct S_02025FF0 {
    u8 _0[0x14EC];
    u8 mode;
    u8 _1[0x189C - 0x14ED];
    u32 blockMask;
};
extern struct S_02025FF0 gMainWorkspace;

struct Entry { s16 kind; u8 _[38]; };
extern struct Entry gEffectGfxTable[];

/* Look up an entry's kind by index and, according to the global mode, return
 * whether it is available: 0 when blocked by the mode, mask or kind, else 1. */
/**
 * Reports whether effect gfx entry index is available: mode 0 always blocks; mode 1 blocks kind 2, and
 * kind 1 when blockMask bit 0 is set; mode 2 blocks kind 3, and kind 2 when blockMask bit 0 is set.
 */
s32 effectGfxAvailable(u16 index)
{
    s32 kindVal = 0;

    switch (gMainWorkspace.mode) {
    case 0:
        goto ret_zero;
    case 1:
        kindVal = gEffectGfxTable[(s16)index].kind;
        break;
    case 2:
        kindVal = gEffectGfxTable[(s16)index].kind - 1;
        break;
    }
    if (kindVal == 1) goto mask_check;
    if (kindVal != 2) return 1;
ret_zero:
    return 0;
mask_check:
    if (gMainWorkspace.blockMask & kindVal) goto ret_zero;
    return 1;
}
