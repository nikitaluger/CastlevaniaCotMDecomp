struct MusicPlayerTrack {
    u8 flags;
    u8 pad0[0x15];
    u8 modM;
    u8 pad1;
    u8 modT;
    u8 pad2;
    u8 lfoSpeedC;
};

void initTrackModulation(struct MusicPlayerTrack *track)
{
    track->lfoSpeedC = 0;
    track->modM = 0;

    if (track->modT == 0)
        track->flags |= 0x0C;
    else
        track->flags |= 0x03;
}
