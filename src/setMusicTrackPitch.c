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

/**
 * Applies a pitch to the music tracks selected by a bit mask: each active track gets the key shift and
 * pitch and is marked for update. Does nothing unless the player's magic ident says it is initialized,
 * and restores the ident afterwards.
 */
void setMusicTrackPitch(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch)
{
    s32 remainingTracks;
    u32 bitMask;
    struct MusicPlayerTrack *track;

    if (mplayInfo->ident != 0x68736D53)
        return;

    mplayInfo->ident++;

    remainingTracks = mplayInfo->trackCount;
    track = mplayInfo->tracks;
    bitMask = 1;

    while (remainingTracks > 0)
    {
        if (trackBits & bitMask)
        {
            if (track->flags & 0x80)
            {
                track->keyShiftX = pitch >> 8;
                track->pitX = pitch;
                track->flags |= 0x0C;
            }
        }

        remainingTracks--;
        track++;
        bitMask <<= 1;
    }

    mplayInfo->ident = 0x68736D53;
}
