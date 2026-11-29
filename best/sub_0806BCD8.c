struct GameState { u8 unk0[0x10]; u32 mode; };
extern struct GameState gMainWorkspace;
extern u8 gGameStatus[];
extern s32 divInt32(s32, s32);

u16 sub_0806BCD8(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3)
{
    u8 *gs = gGameStatus;
    s32 v1 = 0, v2 = 0, v3 = 0, v4 = 0, v5 = 0;
    u8 *gw = (u8 *)&gMainWorkspace;
    if (*gw == 3) return 0;
    if (*(u32 *)(arg2 + 0x8c) != 0) return 0;
    v1 = divInt32(v2, v3);
    return (u16)(v1 + v4 + v5 + (s32)arg0 + (s32)arg1 + (s32)arg3 + (s32)gs);
}

