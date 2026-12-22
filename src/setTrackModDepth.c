/* M4A music player: broadcast a modulation depth to the tracks selected by a
 * bitmask. A depth of zero re-initialises the LFO/modulation state of each
 * affected track. The ident word guards the update against re-entry. */

#define M4A_ID_NUMBER 0x68736D53

struct MusicPlayerTrack {
    u8 flags;          /* 0x00: bit 0x80 = track is running */
    u8 pad[0x16];
    u8 modDepth;       /* 0x17: modulation depth */
    u8 pad2[0x38];
};

struct MusicPlayerInfo {
    u8 pad0[8];
    u8 trackCount;     /* 0x08: number of tracks */
    u8 pad9[0x23];
    struct MusicPlayerTrack *tracks; /* 0x2C: track array */
    u8 pad30[4];
    u32 ident;         /* 0x34: M4A_ID_NUMBER while the player is idle */
};

extern void initTrackModulation(struct MusicPlayerTrack *track);

void setTrackModDepth(struct MusicPlayerInfo *player, u16 trackMask, u8 modDepth)
{
    if (player->ident == M4A_ID_NUMBER) {
        s32 count;
        struct MusicPlayerTrack *track;
        u32 mask;
        player->ident++;
        count = player->trackCount;
        track = player->tracks;
        mask = 1;
        if (count > 0) {
            u8 depth = modDepth;
            do {
                if (trackMask & mask) {
                    u32 active = 0x80;
                    active &= track->flags;
                    if (active != 0) {
                        track->modDepth = modDepth;
                        if (depth == 0)
                            initTrackModulation(track);
                    }
                }
                count--;
                track++;
                mask <<= 1;
            } while (count > 0);
        }
        player->ident = M4A_ID_NUMBER;
    }
}
