extern s32 emitForwardAnimFrame(s32, void *, s32, s32, s32, s32, s32);
extern s32 emitBackwardAnimFrame(s32, void *, s32, s32, s32, s32, s32);

/** Starts animation `animId` on the animator, playing it forward when
 *  `direction` is non-negative and backward otherwise; if the animator already
 *  plays that animation, only merge `flags` into its status byte. */
void setAnimatorAnimation(s32 sprite, void *animator, u16 animId, s32 direction, s32 flags) {
    s16 animIndex;
    u8 flag;
    void *frameTable;
    void *backwardFrameTable;

    flag = (u8)flags;
    animIndex = (s16)animId;
    if (*(s16 *)((s8 *)animator + 0xE) != animIndex) {
        *(s16 *)((s8 *)animator + 0xE) = (s16)animId;
        if (direction >= 0) {
            frameTable = *(void **)((s8 *)animator + 8);
            emitForwardAnimFrame(sprite, animator, *(s32 *)frameTable + (animIndex * 4), *(s32 *)((s8 *)frameTable + 4), *(s32 *)((s8 *)frameTable + 8), *(s32 *)((s8 *)animator + 0x10), (s32)flag);
            return;
        }
        backwardFrameTable = *(void **)((s8 *)animator + 8);
        emitBackwardAnimFrame(sprite, animator, *(s32 *)backwardFrameTable + (animIndex * 4), *(s32 *)((s8 *)backwardFrameTable + 4), *(s32 *)((s8 *)backwardFrameTable + 8), *(s32 *)((s8 *)animator + 0x10), (s32)flag);
        return;
    }
    *(u8 *)animator = (u8)((2 & *(u8 *)animator) | flag);
}
