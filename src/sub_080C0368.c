struct MusicPlayerInfo {
    u8 _0[4];
    u32 status;
    u8 _8[0x2C];
    u32 ident;
};

void sub_080C0368(struct MusicPlayerInfo *mplayInfo)
{
    if (mplayInfo->ident == 0x68736D53)
    {
        mplayInfo->ident++;
        mplayInfo->status &= ~0x80000000;
        mplayInfo->ident = 0x68736D53;
    }
}
