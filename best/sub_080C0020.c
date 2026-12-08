typedef struct SoundChannel {
    u8 flags;
    u8 prio;
    u8 _2[0x2A];
    s32 field2C;
    u8 _30[4];
    struct SoundChannel *next;
} SoundChannel;

typedef struct SoundEngine {
    u8 _0[0x2C];
    void (*fn2C)(s32);
} SoundEngine;

typedef struct SoundPlayer {
    u8 flags;
    u8 _1[0x1F];
    SoundChannel *chans;
} SoundPlayer;

void sub_080C0020(u32 unused, SoundPlayer *player)
{
    SoundChannel *t;
    s32 v;

    if (!(player->flags & 0x80))
        return;
    t = player->chans;
    while (t != 0) {
        if (t->flags != 0) {
            v = t->prio & 7;
            if (v != 0)
                ((SoundEngine *) *(u32 *) 0x03007FF0)->fn2C(v);
            t->flags = 0;
        }
        t->field2C = 0;
        t = t->next;
    }
    player->chans = t;
}
