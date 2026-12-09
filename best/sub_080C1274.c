struct MusicPlayerInfo {
    u8 _0[4];
    u32 status;
    u8 _8[0x14];
    u16 tempoD;
    u16 tempoU;
    u16 tempoI;
    u16 tempoC;
    u16 fadeOI;
    u16 fadeOC;
    u16 fadeOV;
    u8 _2A[0xA];
    u32 ident;
};

void sub_080C1274(struct MusicPlayerInfo *mplayInfo, u16 tempo)
{
    s32 tempoD = mplayInfo->tempoD;

    if (mplayInfo->ident == 0x68736D53)
    {
        mplayInfo->ident++;
        mplayInfo->tempoU = tempo;
        mplayInfo->tempoI = (tempo * tempoD) >> 8;
        mplayInfo->ident = 0x68736D53;
    }
}
