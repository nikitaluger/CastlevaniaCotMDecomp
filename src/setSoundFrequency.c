extern u16 gPcmSamplesPerVBlankTable[];
extern void sub_080C0A08(void);
extern s32 divInt32(s32, s32);

struct SoundInfo {
    u32 ident;
    u8 pcmDmaCounter;
    u8 reverb;
    u8 maxChans;
    u8 masterVolume;
    u8 freq;
    u8 mode;
    u8 c15;
    u8 pcmDmaPeriod;
    u8 maxLines;
    u8 gap[3];
    s32 pcmSamplesPerVBlank;
    s32 pcmFreq;
    s32 divFreq;
};

/**
 * Sets PCM sample rate/timer from a sound mode bitfield: extracts the frequency
 * index (bits 16..19), programs Timer0 and sound DMA timing for that rate,
 * waits two VBlank edges, then enables Timer0.
 */
void setSoundFrequency(u32 freq)
{
    struct SoundInfo *soundInfo = *(struct SoundInfo **)0x03007FF0;
    s32 samplesPerVBlank;
    s32 pcmSampleRate;

    freq = (freq & 0xF0000) >> 16;
    soundInfo->freq = freq;
    samplesPerVBlank = gPcmSamplesPerVBlankTable[freq - 1];
    soundInfo->pcmSamplesPerVBlank = samplesPerVBlank;
    soundInfo->pcmDmaPeriod = divInt32(1584, samplesPerVBlank);

    pcmSampleRate = divInt32(597275 * samplesPerVBlank + 5000, 10000);
    soundInfo->pcmFreq = pcmSampleRate;

    soundInfo->divFreq = (divInt32(16777216, pcmSampleRate) + 1) >> 1;

    *(volatile u16 *)0x04000102 = 0;

    {
        volatile u16 *tm0cntL = (volatile u16 *)0x04000100;
        *tm0cntL = -(divInt32(280896, samplesPerVBlank));
    }

    sub_080C0A08();

    while (*(volatile u8 *)0x04000006 == 159)
        ;

    while (*(volatile u8 *)0x04000006 != 159)
        ;

    *(volatile u16 *)0x04000102 = 0x80;
}
