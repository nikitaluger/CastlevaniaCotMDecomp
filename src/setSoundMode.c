void setSoundFrequency(s32);
void resetSoundEngine(void);

/* m4a/MP2k sound-engine shared state; its pointer lives at 0x03007FF0.
 * magic 0x68736D53 ("Smsh") guards access and is bumped while settings change. */
struct SoundInfo {
    u32 magic;           /* 0x00 */
    u8 _0x04;
    u8 volume;           /* 0x05 */
    u8 panning;          /* 0x06 */
    u8 extFreq;          /* 0x07 */
    u8 _0x08[0x48];
    u8 palette[0x300];   /* 0x50: 12 channel entries of 0x40 bytes */
};

/* Apply a sound-mode bitfield: master volume (0xFF), panning plus channel-palette
 * clear (0xF00), external frequency (0xF000), sound-register bits (0xB00000), and
 * a channel/sound reset (0xF0000). Restore the magic afterwards to publish it. */
/**
 * Applies a sound mode bitfield to the sound engine: volume (bits 0-6), panning and channel palette
 * clear (bits 8-11), external frequency (bits 12-15), sound control register bits (bits 20-21, 23),
 * and channel/sound reset (bits 16-19). Uses a magic guard to publish changes atomically.
 */
void setSoundMode(s32 mode)
{
    struct SoundInfo *soundInfo;
    u32 bitfield;
    u8 *palettePtr;

    soundInfo = *(struct SoundInfo **)0x03007FF0;
    if (soundInfo->magic != 0x68736D53) return;
    soundInfo->magic = soundInfo->magic + 1;

    bitfield = mode & 0xFF;
    if (bitfield != 0) {
        soundInfo->volume = bitfield & 0x7F;
    }
    bitfield = mode & 0xF00;
    if (bitfield != 0) {
        soundInfo->panning = bitfield >> 8;
        bitfield = 12;
        palettePtr = soundInfo->palette;
        do {
            *palettePtr = 0;
            bitfield--;
            palettePtr += 0x40;
        } while (bitfield != 0);
    }
    bitfield = mode & 0xF000;
    if (bitfield != 0) {
        soundInfo->extFreq = bitfield >> 12;
    }
    bitfield = mode & 0xB00000;
    if (bitfield != 0) {
        bitfield = (bitfield & 0x300000) >> 14;
        *(u8 *)0x04000089 = (*(u8 *)0x04000089 & 0x3F) | bitfield;
    }
    bitfield = mode & 0xF0000;
    if (bitfield != 0) {
        resetSoundEngine();
        setSoundFrequency(bitfield);
    }
    soundInfo->magic = 0x68736D53;
}
