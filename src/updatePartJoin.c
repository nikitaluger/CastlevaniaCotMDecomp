extern s32 divideInt(s32, s32);
extern void *gTrigFuncTable[6];

/* Part-join constants (candidate-local: the shared header cannot currently be
 * extended without disturbing an unrelated matched function). */
#define PART_JOIN_RADIUS_DELTA  0xFFFF8000 /* -0x8000: radius shrunk per call */
#define PART_JOIN_DONE_LIMIT    0x3FFFF    /* radius <= this settles the part */
#define PART_JOIN_MODE_A        0          /* position -> owner+0x5C / +0x6C */
#define PART_JOIN_MODE_B        1          /* position -> owner+0x6C / +0x7C */
#define PART_JOIN_MODE_C        2          /* same destination as MODE_B */
#define PART_JOIN_MODE_STATE    3          /* position -> state+8 / +0xC */
#define PART_JOIN_MODE_FINAL    4          /* like STATE, but unhides the sprite */
#define PART_JOIN_VISIBLE_MASK  0xBF       /* clears sprite flag bit 0x40 */
#define PART_JOIN_COUNTER_STEP  0x400      /* sprite counter increment */
#define PART_JOIN_ANGLE_STEP    0x200      /* polar angle increment */
#define PART_JOIN_ANGLE_QUARTER 0x4000     /* quarter turn for the second lookup */
#define PART_JOIN_SCALE_LIMIT   0x10000    /* scale above this is clamped */
#define PART_JOIN_SCALE_CLAMP   0xFFFF     /* clamped scale value */
#define PART_JOIN_SCALE_SHIFT   4
#define PART_JOIN_TRIG_SHIFT    8
#define PART_JOIN_ORIGIN_X      0x16C      /* base world X in the origin block */
#define PART_JOIN_ORIGIN_Y      0x170      /* base world Y in the origin block */

/* Advance one part of the join timeline: shrink its polar radius, place the
 * part at the shared origin plus an advancing-angle trig offset, store the
 * result in the destination picked by its mode, and return 1 once it settles. */
s32 updatePartJoin(u8 *origin, u8 *join) {
    u8 *sprite = *(u8 **)(*(u8 **)join + 0x38);
    u8 *destState = *(u8 **)(*(u8 **)join + 0x3C);
    s32 trigShifted, trigDirect;
    s32 scale;
    s32 posX, posY;
    u8 joinMode;

    if (!*(u8 **)join) return 1;

    *(s32 *)(join + 8) = *(s32 *)(join + 8) + PART_JOIN_RADIUS_DELTA;
    if (*(s32 *)(join + 8) <= PART_JOIN_DONE_LIMIT) {
        if (*(u8 *)(join + 0x10) != PART_JOIN_MODE_FINAL) {
            ((void (*)(u8 *))*(u32 *)(*(u8 **)join + 0x24))(*(u8 **)join);
            *(u32 *)join = 0;
            goto return_one;
        }
        *(u8 *)(sprite + 0x2A) &= PART_JOIN_VISIBLE_MASK;
        goto return_one;
    }

    goto main;

return_one:
    return 1;

main:
    *(u16 *)(sprite + 8) = *(u16 *)(sprite + 8) + PART_JOIN_COUNTER_STEP;
    scale = divideInt(*(s32 *)(join + 0xC) << PART_JOIN_SCALE_SHIFT, *(volatile s32 *)(join + 8)) << PART_JOIN_SCALE_SHIFT;
    if ((u32)scale > PART_JOIN_SCALE_LIMIT) scale = PART_JOIN_SCALE_CLAMP;
    *(u16 *)(sprite + 4) = scale;
    *(u16 *)(sprite + 6) = scale;

    trigShifted = ((s32 (*)(s32))gTrigFuncTable[0])(*(s32 *)(join + 4) + PART_JOIN_ANGLE_QUARTER);
    posX = *(s32 *)(origin + PART_JOIN_ORIGIN_X) + (*(s32 *)(join + 8) >> PART_JOIN_TRIG_SHIFT) * (trigShifted >> PART_JOIN_TRIG_SHIFT);

    trigDirect = ((s32 (*)(s32))gTrigFuncTable[0])(*(s32 *)(join + 4));
    posY = *(s32 *)(origin + PART_JOIN_ORIGIN_Y) + (*(s32 *)(join + 8) >> PART_JOIN_TRIG_SHIFT) * (trigDirect >> PART_JOIN_TRIG_SHIFT);

    joinMode = *(u8 *)(join + 0x10);
    switch (joinMode) {
    case PART_JOIN_MODE_A: *(u32 *)(*(u8 **)join + 0x5C) = posX; *(u32 *)(((u8 *volatile *)join)[0] + 0x6C) = posY; break;
    case PART_JOIN_MODE_B:
    case PART_JOIN_MODE_C: *(u32 *)(*(u8 **)join + 0x6C) = posX; *(u32 *)(((u8 *volatile *)join)[0] + 0x7C) = posY; break;
    case PART_JOIN_MODE_STATE:
    case PART_JOIN_MODE_FINAL: *(s32 *)(destState + 8) = posX; *(s32 *)(destState + 0xC) = posY; break;
    }
    *(s32 *)(join + 4) += PART_JOIN_ANGLE_STEP;
    return 0;
}
