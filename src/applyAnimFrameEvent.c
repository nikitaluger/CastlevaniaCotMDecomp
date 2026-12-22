extern void sub_08011528(void);
struct AnimFrame { u8 pad[2]; u16 value; };
/**
 * Advances the animation track, then when the current frame's event value differs from the previous
 * one, nudges the fixed-point accumulator by ±2.0 (0x20000) based on the event id (0x24, 0x2A, 0x27)
 * and remembers the event value. Shared by sprite tilt and aim logic.
 */
void applyAnimFrameEvent(void *unused, u8 *track, u8 *accumulator, u8 *state) {
    sub_08011528();
    if ((((struct AnimFrame *)((u8 *)*(*(s32 **)(track + 8)) + (*(s16 *)(track + 0xE) + *(u8 *)(track + 1)) * 4 - 4))->value) != (*(u16 *)(state + 0x3E))) {
        switch ((((struct AnimFrame *)((u8 *)*(*(s32 **)(track + 8)) + (*(s16 *)(track + 0xE) + *(u8 *)(track + 1)) * 4 - 4))->value)) {
        case 0x24:
            *(s32 *)(accumulator + 0xC) += 0x20000;
            break;
        case 0x2A:
            *(s32 *)(accumulator + 0xC) += 0xFFFE0000;
            break;
        case 0x27:
            if ((*(u16 *)(state + 0x3E)) == 0x24) {
                *(s32 *)(accumulator + 0xC) += 0xFFFE0000;
            } else {
                *(s32 *)(accumulator + 0xC) += 0x20000;
            }
            break;
        }
        *(u16 *)(state + 0x3E) = ((struct AnimFrame *)((u8 *)*(*(s32 **)(track + 8)) + (*(s16 *)(track + 0xE) + *(u8 *)(track + 1)) * 4 - 4))->value;
    }
}
