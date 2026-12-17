struct MusicPlayerTrack {
    u8 flags;
    u8 pad0[0xa];
    u8 keyShiftX;
    u8 pad1;
    u8 pitX;
    u8 pad2[0x50 - 0xe];
};

struct MusicPlayerInfo {
    u8 pad0[8];
    u8 trackCount;
    u8 pad1[0x23];
    struct MusicPlayerTrack *tracks;
    u8 pad2[4];
    u32 ident;
};

void sub_080C1304(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch)
{
    s32 i;
    u32 bit;
    struct MusicPlayerTrack *track;

    if (mplayInfo->ident != 0x68736D53)
        return;

    mplayInfo->ident++;

    i = mplayInfo->trackCount;
    track = mplayInfo->tracks;
    bit = 1;

    while (i > 0)
    {
        if (trackBits & bit)
        {
            if (track->flags & 0x80)
            {
                track->keyShiftX = pitch >> 8;
                track->pitX = pitch;
                track->flags |= 0x0C;
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = 0x68736D53;
}
