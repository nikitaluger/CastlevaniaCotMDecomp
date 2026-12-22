extern void initTrackModulation(void *);
struct MusicPlayerTrack { u8 flags; u8 pad[0x18]; u8 modType; u8 pad2[0x36]; };
struct MusicPlayerInfo { u8 pad0[8]; u8 trackCount; u8 pad9[0x23]; struct MusicPlayerTrack *tracks; u8 pad30[4]; u32 ident; };

/** Sets the modulation type on the music tracks selected by a bit mask and
 *  re-initialises modulation on those tracks when the type is zero. Guarded by
 *  the player's magic ident, which is bumped during the update and restored. */
void setMusicTrackModulation(struct MusicPlayerInfo *mplayInfo, u16 trackMask, u8 modType)
{
    if (mplayInfo->ident == 0x68736D53) {
        s32 remainingTracks;
        struct MusicPlayerTrack *track;
        u32 bitMask;
        mplayInfo->ident++;
        remainingTracks = mplayInfo->trackCount;
        track = mplayInfo->tracks;
        bitMask = 1;
        if (remainingTracks > 0) {
            u8 type = modType;
            do {
                if (trackMask & bitMask) {
                    u32 flag = 0x80;
                    flag &= track->flags;
                    if (flag != 0) {
                        track->modType = modType;
                        if (type == 0)
                            initTrackModulation(track);
                    }
                }
                remainingTracks--;
                track++;
                bitMask <<= 1;
            } while (remainingTracks > 0);
        }
        mplayInfo->ident = 0x68736D53;
    }
}
