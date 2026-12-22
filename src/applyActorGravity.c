struct S_02025368 { u8 pad[0x3BE]; u16 w; };
struct S_02021E90 { u8 pad[0x146E]; u16 w; };
struct S_02025FF0_A { u8 pad[0x24]; u32 flag; u8 pad2[2]; u16 w; };
extern struct S_02025368 gGameStatus;
extern struct S_02021E90 gCameraState;
extern struct S_02025FF0_A gMainWorkspace;
extern u8 gEnemyParamTable[];

/**
 * Adjusts an actor's vertical speed: sets its zone flag when the active area mask (workspace or
 * camera) does not overlap the game status bits, and while the actor is rising in that zone adds
 * gravity scaled by its enemy parameter entry.
 */
void applyActorGravity(void *arg0, void *arg1, void *arg2) {
    u8 *actor = (u8 *)arg1;
    u8 *motion = (u8 *)arg2;
    struct S_02025368 *gameFlags = &gGameStatus;
    struct S_02025FF0_A *workspace = &gMainWorkspace;
    s32 vertSpeed;
    s32 rawSpeed;

    if (workspace->flag != 0) {
        if ((workspace->w & gameFlags->w) == 0)
            *(u32 *)(actor + 0x50) = 1;
    } else {
        if ((gCameraState.w & gameFlags->w) == 0)
            *(u32 *)(actor + 0x50) = 1;
    }
    rawSpeed = *(s32 *)(motion + 0x0C);
    vertSpeed = rawSpeed;
    if (vertSpeed < 0 && *(u32 *)(actor + 0x50) != 0) {
do {
        u8 *paramTable = gEnemyParamTable;
        vertSpeed += *(u32 *)(paramTable + *(u32 *)(actor + 0x44) * 0x58) * 3;
        *(s32 *)(motion + 0x0C) = vertSpeed;
} while (0);
}
}
