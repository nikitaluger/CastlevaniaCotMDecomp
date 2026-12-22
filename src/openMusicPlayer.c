s32 sub_080C0758(void *);
void sub_080BFDB4(void *);   /* per-frame music player update */

struct MusicPlayerInfo;

/* Sound engine work area; ident 0x68736D53 marks it as running. */
struct SoundEngine {
    u32 ident;                          /* 0x00 */
    u8 _4[0x1C];
    void (*mplayMain)(void *);          /* 0x20 */
    struct MusicPlayerInfo *mplayInfo;  /* 0x24 */
};

/* A music player, linked into the sound engine's active player. */
struct MusicPlayerInfo {
    u8 _0[4];
    u32 status;                            /* 0x04, 0x80000000 while active */
    u8 trackCount;                         /* 0x08 */
    u8 _9[0x23];
    s8 *tracks;                            /* 0x2C */
    void *tone;                            /* 0x30 */
    u32 ident;                             /* 0x34 */
    void (*prevMplayMain)(void *);         /* 0x38 */
    struct MusicPlayerInfo *prevMplayInfo; /* 0x3C */
};

/* Open up to 16 tracks on a music player and link it into the sound engine:
 * initialise the player, clear the first byte of each 0x50-byte track, save
 * the engine's current player link and install this player together with the
 * per-frame update callback. */
/**
 * Open up to 16 tracks on a music player and link it into the sound engine: when the engine is
 * running, initialise the player, attach the track buffer, mark it active and clear each 0x50-byte
 * track, then save the engine's previous player link and install this player with its per-frame update
 * callback.
 */
void openMusicPlayer(struct MusicPlayerInfo *player, s8 *trackData, int requestedTracks)
{
    void (*temp_r0)(void *);
    s32 temp_r1;
    s8 *trackPtr;
    u8 remaining;
    struct SoundEngine *temp_r5;

    trackPtr = trackData;
    remaining = requestedTracks;
    if (remaining != 0)
    {
        if (((u32) remaining) > 0x10U)
        {
            remaining = 0x10;
        }
        temp_r5 = *(struct SoundEngine **) 0x03007FF0;
        temp_r1 = temp_r5->ident;
        if (temp_r1 == 0x68736D53)
        {
            temp_r5->ident = temp_r1 + 1;
            sub_080C0758(player);
            player->tracks = trackPtr;
            player->trackCount = remaining;
            player->status = 0x80000000;
            if (remaining != 0)
            {
                do
                {
                    *trackPtr = 0;
                    remaining -= 1;
                    trackPtr += 0x50;
                }
                while (remaining != 0);
            }
            temp_r0 = temp_r5->mplayMain;
            if (temp_r0 != NULL)
            {
                player->prevMplayMain = temp_r0;
                player->prevMplayInfo = temp_r5->mplayInfo;
                temp_r5->mplayMain = NULL;
            }
            temp_r5->mplayInfo = player;
            temp_r5->mplayMain = sub_080BFDB4;
            temp_r5->ident = 0x68736D53;
            player->ident = 0x68736D53;
        }
    }
}
