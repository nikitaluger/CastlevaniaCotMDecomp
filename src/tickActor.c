s32 updateObjectDisplayState(void *, void *);
void updateObjectScreenPosition(u8, s32, s32);
void sub_080C31E0(void *, void *);

/**
 * Per-frame actor update. Programs two graphics-state halfwords when the
 * actor's kind byte is set, lets the display state handle the frame if it
 * can, and otherwise steps the script: bump the step index, run the command
 * handler from the actor's command table, then restore the index. Finally the
 * actor's screen position is refreshed from its kind, X and Y.
 */
void tickActor(u8 *actor) {
    u8 *sprite = *(u8 **)(actor + 0x38);
    u8 *work = *(u8 **)(actor + 0x3C);
    u8 *kind = actor + 0x70;
    if (*kind != 0) {
        volatile u16 *p = (volatile u16 *)0x03000830;
        u16 gfxWord0 = 0x3F44;
        p[2] = gfxWord0;
        {
            u16 gfxWord1 = 0x0A06;
            p[3] = gfxWord1;
        }
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        s32 stepOffset;
        u8 command;
        u8 *stepPtr;
        *(u32 *)(actor + 0x14) = 0x0866FD78;
        *(u16 *)(actor + 0x22) = *(u16 *)(actor + 0x22) + 1;
        stepOffset = *(s16 *)(actor + 0x22) * 2;
        *(u8 *)((u32)stepOffset + (u32)actor + 0x19) = *(u8 *)((u32)stepOffset + (u32)actor + 0x19) + 1;
        stepOffset = *(s16 *)(actor + 0x22) * 2;
        stepPtr = actor;
        stepPtr += 0x18;
        stepPtr += stepOffset;
        command = *stepPtr;
        sub_080C31E0(actor, *(void **)(command * 4 + *(u32 *)(actor + 0x14)));
        *(u16 *)(actor + 0x22) = *(u16 *)(actor + 0x22) - 1;
    }
    updateObjectScreenPosition(*kind, *(s32 *)(actor + 0x4C), *(s32 *)(actor + 0x5C));
}
