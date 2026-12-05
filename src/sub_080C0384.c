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

void sub_080C0384(struct MusicPlayerInfo *mplayInfo, u16 speed)
{
    if (mplayInfo->ident == 0x68736D53)
    {
        mplayInfo->ident++;
        mplayInfo->fadeOC = speed;
        mplayInfo->fadeOI = speed;
        mplayInfo->fadeOV = (64 << 2);
        mplayInfo->ident = 0x68736D53;
    }
}
