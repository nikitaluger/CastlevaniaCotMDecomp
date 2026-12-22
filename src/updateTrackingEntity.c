extern void setAnimationFrame(u8 *, u8 *, s32, s32);
extern void advanceMotion(void *, s32);
extern void setSpriteFlip(u8 *, u32);
extern s32 isPointWithinRange(u8 *, s32, s32, s32, s32);
extern void sub_08014B1C(u8 *, u8 *, s32, s32);
extern void setRandomMotionOffsets(u8 *, u8 *);
extern s32 sub_080C31E0(s32, s32);
struct S_02025FF0_1728 { u8 _0[0x1728]; u32 worldX; u32 worldY; };
extern struct S_02025FF0_1728 gMainWorkspace;

/* Updates a tracking entity: sets the target's animation state, combines the
 * shared world origin with local offsets, moves the tracked point when the
 * target is close enough, dispatches a message through the entity's table and
 * advances a phase counter. */
/* Updates a tracking entity: sets the target's animation state, combines the shared world origin with local offsets, moves the tracked point when the target is close enough, dispatches a message through the entity's table and advances a phase counter. */ void updateTrackingEntity(u8 *arg0) {
    u8 *targetObj;
    u8 *state;
    u8 *stateTail;
    u8 *ctrl;
    s32 posX;
    s32 posY;
    u8 *msgEntry;
    u8 msgIndex;
    s32 byteIndex;

    targetObj = *((u8 **)(arg0 + 0x38));
    state = *((u8 **)(arg0 + 0x3C));
    stateTail = state + 0x34;
    ctrl = state + 0x48;
    setAnimationFrame(targetObj, stateTail, 0, 1);
    posX = gMainWorkspace.worldX + *((u32 *)(ctrl + 0x08));
    posY = gMainWorkspace.worldY + *((u32 *)(ctrl + 0x0C));
    if (isPointWithinRange(state, posX, posY, 0x80 << 13, 0x80 << 13) == 1) {
        setRandomMotionOffsets(state + 0x50, state + 0x54);
    }
    sub_08014B1C(state, state + 0x7C, posX, posY);
    setSpriteFlip(targetObj, *((u32 *)(ctrl + 0x38)));
    *(u32 *)((u8 *)arg0 + 0x14) = 0x0866D9A0;
    *(u16 *)((u8 *)arg0 + 0x22) = *(u16 *)((u8 *)arg0 + 0x22) + 1;
    ((u8 *)arg0 + *(s16 *)((u8 *)arg0 + 0x22) * 2)[0x19]++;
    byteIndex = (s32)(s16)(*(s16 *)((u8 *)arg0 + 0x22)) * 2;
    msgEntry = (u8 *)arg0;
    msgEntry += 0x18;
    msgEntry += byteIndex;
    msgIndex = *msgEntry;
    sub_080C31E0((s32)arg0, *(s32 *)((u32)(msgIndex * 4) + *(u32 *)((u8 *)arg0 + 0x14)));
    *(u16 *)((u8 *)arg0 + 0x22) = *(u16 *)((u8 *)arg0 + 0x22) - 1;
    *(u32 *)(ctrl + 0x18) = (*(u32 *)(ctrl + 0x18) + (0x80 << 4)) & 0xFFFF;
    advanceMotion(state + 0xA8, 0);
}
