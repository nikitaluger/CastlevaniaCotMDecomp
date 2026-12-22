extern void initCrossfadeGfxState(void);
extern void sub_080C31E0(void *, s32);

/* Runs a 16-frame screen-effect countdown: on every fourth frame updates the
 * effect state colours, and when the counter reaches 16 clears the hidden flag
 * on this sprite and all linked sprites, restores the effect state and ends the
 * script. */
/**
 * Per-frame step of the screen crossfade effect: sets the effect colour, counts frames (updating the
 * fade value every fourth frame), and on the 16th frame clears the hidden flag of this sprite and all
 * linked sprites, restores the crossfade state and ends the script.
 */
void runCrossfadeEffectStep(u8 *entity) {
    u8 *entityBase = entity;
    vu16 *gfxState = (vu16 *)0x03000830;
    u16 effectColor = 0x3F40;
    u8 phase;
    u8 *countPtr;
    u32 count;
    u8 fade;
    u8 *node;

    gfxState[2] = effectColor;
    phase = *(u16 *)(entityBase + 0x22) & 3;
    if (phase == 0) {
        countPtr = entityBase + 0x5C;
        count = *countPtr + 1;
        *countPtr = count;
        fade = *(entityBase + 0x60);
        gfxState[3] = (fade << 8) | *countPtr;
        if ((u8)count == 0x10) {
            gfxState[2] = phase;
            {
                u8 *linked;
                u16 *flags;
                linked = (u8 *)(*(vu32 *)(entityBase + 0x28));
                flags = (u16 *)(*(u8 **)(linked + 0x38) + 2);
                *flags &= (0xFBFF);
                node = *(u8 **)(*(vu32 *)(entityBase + 0x28) + 0x30);
                while (node != NULL) {
                    u8 *nodeSprite = *(u8 **)(node + 0x38);
                    if (nodeSprite != NULL)
                        *(u16 *)(nodeSprite + 2) &= 0xFBFF;
                    node = *(u8 **)(node + 0x2C);
                }
            }
            initCrossfadeGfxState();
            sub_080C31E0(entityBase, *(s32 *)(entityBase + 0x24));
        }
    }
}
