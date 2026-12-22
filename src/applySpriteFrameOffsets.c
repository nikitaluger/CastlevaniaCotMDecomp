extern u16 gSpriteAffineParamsDefault[];
extern u16 gSpriteAffineParamsAlt[];
extern u16 gSpriteAffineParamsExtra[];
struct StDDF0 { u8 pad[0x28]; u8 * volatile field28; };
/**
 * Applies a sprite's affine-matrix parameters for its current frame. It picks one of three s16
 * parameter tables from the frame value at sprite+0x28 and copies the four entries into the matrix at
 * state->field28+6 as pa, pb, pc and pd.
 */
void applySpriteFrameOffsets(void *sprite, void *spriteState) {
    struct StDDF0 *state = spriteState;
    u16 *affineParams = gSpriteAffineParamsDefault;
    u16 frame = *(u16 *)((u8 *)sprite + 0x28);
    switch (frame - 8) {
    case 0:
    case 3:
    case 6:
    case 12:
    case 15:
    case 18:
        affineParams = gSpriteAffineParamsAlt;
        break;
    case 9:
        affineParams = gSpriteAffineParamsExtra;
        break;
    }
    *(u16 *)(state->field28 + 6) = affineParams[0];
    *(u16 *)(state->field28 + 8) = affineParams[1];
    *(u16 *)(state->field28 + 0xA) = affineParams[2];
    *(u16 *)(state->field28 + 0xC) = affineParams[3];
}
