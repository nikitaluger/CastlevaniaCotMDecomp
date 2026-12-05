s32 getAngleFromDelta(s32, s32);
void setObjectAnimation(s32, s32, s32, s32);
void advanceAnimTrack(s32, s32);
void advanceMotion(s32, s32);
void setPolarOffset(s32, s32, s32);
s32 getAngleTurnDirection(s32, s32);
void startScriptStep(void *, void *, s32);

struct S_02025FF0 { u8 _0[0x174C]; u32 playerX; u32 playerY; };
extern struct S_02025FF0 gMainWorkspace;
extern s32 gScriptCmdCallbackTable;

/* Per-frame update for a homing entity: refresh its animation, toggle between
 * two animation IDs when a state flag is set, turn its heading toward the player
 * by a fixed angular step and apply it, then fire an effect when the acting
 * child's flag reaches 0x1E. */
/* Per-frame update for a homing entity: refresh its animation, toggle between two animation IDs when a state flag is set, turn its heading toward the player by a fixed angular step and apply it, then fire an effect when the acting child's flag reaches 0x1E. */ void updateHomingChaser(u8 *self) {
    s32 view, actor, anim, motion;

    view = *(s32 *)(self + 0x38);
    actor = *(s32 *)(self + 0x3C);
    anim = actor;
    anim += 0x34;
    motion = actor;
    motion += 0x48;
    advanceAnimTrack(view, anim);
    if (*(u8 *)anim & 2) {
        if (*(s16 *)(anim + 0xE) == 0x47)
            setObjectAnimation(view, anim, 0x45, 0);
        else
            setObjectAnimation(view, anim, 0x47, 0);
    }
    {
        s32 angle = *(s32 *)motion;
        *(s32 *)motion = *(s32 *)motion + getAngleTurnDirection(angle, getAngleFromDelta(gMainWorkspace.playerY - *(s32 *)(actor + 0xC), gMainWorkspace.playerX - *(s32 *)(actor + 8))) * 0x140;
    }
    setPolarOffset(actor, *(s32 *)motion, *(s32 *)(motion + 4));
    advanceMotion(actor, 0);
    {
        u8 *child = (u8 *)((s32)((s16)*(s16 *)(self + 0x22) * 2) + (s32)self);
        if (child[0x19] == 0x1E) {
            child[0x19] = 0;
            { void **effectTable = (void **)&gScriptCmdCallbackTable; startScriptStep(self + 0x18, self + 0x22, (s32)*effectTable); }
        }
    }
}
