/* Grow a sprite's X/Y scale by 0x10 each frame; abort the script once its X
 * scale passes 0x3FF or the current room/mode changes. */
extern s32 checkGlobalStateChange(void *, void *, void *);
extern void sub_0806D588(void *, void *);
extern void stepDelayTimer(void *, void *);
extern void sub_080C31E0(void *, s32);
extern u8 gMainWorkspace[];

/**
 * Grows a sprite's X/Y scale each frame and aborts the actor's script once the X scale passes its
 * limit, the game mode switches to the abort mode, or the action state goes idle with a pending
 * room/mode flag.
 */
void updateSpriteScale(u8 *actor) {
    u8 *extraActor = *(u8 **)(actor + 0x6C);
    u8 *mover = extraActor + 4;
    u8 *sprite = *(u8 **)(actor + 0x38);

    if (checkGlobalStateChange(actor, sprite, mover) == 0) {
        sub_0806D588(sprite, mover);
        *(u16 *)(sprite + 4) = *(u16 *)(sprite + 4) + 0x10;
        *(u16 *)(sprite + 6) = *(u16 *)(sprite + 6) + 0x10;
        stepDelayTimer(extraActor + 0x20, sprite);
        if (*(s16 *)(sprite + 4) > 0x3FF) {
            sub_080C31E0(actor, *(s32 *)(actor + 0x24));
        } else {
            u8 *workspace = gMainWorkspace;
            if ((workspace[0x173A] == 0x1C) ||
                ((workspace[0x14ED] == 0) && (*(u32 *)(workspace + 0x10) != 0))) {
                sub_080C31E0(actor, *(s32 *)(actor + 0x24));
            }
        }
    }
}
