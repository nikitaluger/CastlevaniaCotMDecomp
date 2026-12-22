/* Grow a sprite's X/Y scale by 0x10 each frame; abort the script once its X
 * scale passes 0x3FF or the current room/mode changes. */
extern s32 checkGlobalStateChange(void *, void *, void *);
extern void sub_0806D588(void *, void *);
extern void stepDelayTimer(void *, void *);
extern void sub_080C31E0(void *, s32);
extern u8 gMainWorkspace[];

/* Constants for the grow step (kept candidate-local: the shared header edit
 * collided with names used by other matched functions). */
#define SPRITE_GROW_STEP 0x10
#define SPRITE_GROW_LIMIT 0x3FF
#define GW_GAME_MODE 0x173A
#define GW_ACTION_STATE 0x14ED
#define GW_UNK_FLAG 0x10

/**
 * Grow the attached sprite's X/Y scale by 0x10 each frame while the actor may
 * keep updating. End the script step once the X scale passes 0x3FF or the
 * current room/mode changes.
 */
void growSpriteScale(u8 *self) {
    u8 *actor = *(u8 **)(self + 0x6C);
    u8 *mover = actor + 4;
    u8 *sprite = *(u8 **)(self + 0x38);

    if (checkGlobalStateChange(self, sprite, mover) == 0) {
        sub_0806D588(sprite, mover);
        *(u16 *)(sprite + 4) = *(u16 *)(sprite + 4) + SPRITE_GROW_STEP;
        *(u16 *)(sprite + 6) = *(u16 *)(sprite + 6) + SPRITE_GROW_STEP;
        stepDelayTimer(actor + 0x20, sprite);
        if (*(s16 *)(sprite + 4) > SPRITE_GROW_LIMIT) {
            sub_080C31E0(self, *(s32 *)(self + 0x24));
        } else {
            u8 *state = gMainWorkspace;
            if ((state[GW_GAME_MODE] == 0x1C) ||
                ((state[GW_ACTION_STATE] == 0) && (*(u32 *)(state + GW_UNK_FLAG) != 0))) {
                sub_080C31E0(self, *(s32 *)(self + 0x24));
            }
        }
    }
}
