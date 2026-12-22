extern void setObjectAnimationFrame(void *, void *, s32, s32);
extern s64 sub_080979EC(void *);
extern void invokeScriptStep(void *, void *, u32);
extern s16 actorStateAnimationTable[][2];

/**
 * One step of an actor's AI script. Clears the sprite highlight bit, then bails
 * out while the actor's status flags are busy (bits 2 or 4), while the work
 * slot is already marked done, or while the player is in range. Otherwise it
 * picks an animation frame from actorStateAnimationTable for the current work
 * index, marks the work done, and advances the script through the callback
 * table.
 */
void stepActorAiScript(void *self) {
    u8 *sprite;
    u8 *status;
    u8 *work;
    u8 *animState;
    u16 statusFlags;
    u32 tmp;
    u32 zero;
    s16 *frameTable;
    s16 frame;

    sprite = *(u8 **)((u8 *)self + 0x38);
    status = *(u8 **)((u8 *)self + 0xAC);
    work = *(u8 **)((u8 *)self + 0x3C);
    animState = work + 0x1C;
    *(u8 *)(sprite + 0x2A) &= 0xBF;
    statusFlags = *(u16 *)(*(u8 **)(status + 4) + 6);
    tmp = 2 & statusFlags;
    if (tmp) return;
    tmp = 4;
    tmp &= statusFlags;
    if (tmp) return;
    if (*(s16 *)(work + 0x18) == 1) return;
    if ((s32)sub_080979EC(self) != 0) return;
    frameTable = (s16 *)actorStateAnimationTable;
    tmp = *(s32 *)work;
    frame = frameTable[tmp * 2];
    setObjectAnimationFrame(sprite, animState, frame, 0);
    zero = 0;
    *(u16 *)(work + 0x16) = 1;
    *(u8 *)(*(u8 **)(work + 4) + 1) = 7;
    *(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 0x22) * 2 + 0x19) = zero;
    {
        u32 *litp = (u32 *)0x08671BB0;
        invokeScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *litp);
    }
}
