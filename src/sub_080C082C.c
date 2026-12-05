extern u16 D_0810C8DE[];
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

void sub_080C082C(u32 freq)
{
    struct SoundInfo *soundInfo = *(struct SoundInfo **)0x03007FF0;
    s32 samples;
    s32 pcmFreq;

    freq = (freq & 0xF0000) >> 16;
    soundInfo->freq = freq;
    samples = D_0810C8DE[freq - 1];
    soundInfo->pcmSamplesPerVBlank = samples;
    soundInfo->pcmDmaPeriod = divInt32(1584, samples);

    pcmFreq = divInt32(597275 * samples + 5000, 10000);
    soundInfo->pcmFreq = pcmFreq;

    soundInfo->divFreq = (divInt32(16777216, pcmFreq) + 1) >> 1;

    *(volatile u16 *)0x04000102 = 0;

    {
        volatile u16 *tm0cntL = (volatile u16 *)0x04000100;
        *tm0cntL = -(divInt32(280896, samples));
    }

    sub_080C0A08();

    while (*(volatile u8 *)0x04000006 == 159)
        ;

    while (*(volatile u8 *)0x04000006 != 159)
        ;

    *(volatile u16 *)0x04000102 = 0x80;
}
