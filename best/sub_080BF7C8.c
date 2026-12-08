/* sub_080BF7C8 - MP2K/M4A sound engine main routine.
 *
 * Measured attempt: only the Thumb prefix is expressible in C.  From 0x080BF83E the
 * routine switches to ARM state (adr r1,.+4 ; bx r1) and runs hand-written ARM mixing
 * code at 0x080BF844 (ldrsb/mul/asr/strb loop), then switches back (add r0,pc,#0x2f ;
 * bx r0).  A Thumb-only agbcc cannot emit ARM opcodes on any execution path, so the
 * full function can never be reproduced from C.  This source models the prefix only. */

extern u8 gSoundWorkAreaPtr[];   /* 0x03007FF0: pointer to the MP2K work area */
extern u8 gSoundId[];            /* the word compared against the "Smsh" magic */

struct SoundArea {
    u32 magic;                   /* 0x00: 0x68736D53 */
};

s32 sub_080BF7C8(void)
{
    struct SoundArea *area;

    area = *(struct SoundArea **)gSoundWorkAreaPtr;
    if (area->magic != 0x68736D53)
        return 0;
    area->magic++;
    return 0;
}
