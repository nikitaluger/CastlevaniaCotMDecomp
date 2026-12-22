extern void *spawnBudgetedEffect(s32, s32);

/* The spawn-object free-list pointer sits at the end of the game-state block. */
struct GameState { u8 _pad[0x1870]; u32 spawnPool; };
extern struct GameState gMainWorkspace;

struct Sprite { u8 _pad[2]; u16 flags; };
struct MotionState { u8 _pad[8]; u32 x; u32 y; };

/* Called when the sprite's animation reaches frame 7: spawn effect 0x11B just in
 * front of the actor, 24px above it, moving horizontally away from the facing
 * direction at 2px per frame. */
/**
 * Spawns effect 0x11B in front of the actor when its sprite animation reaches frame 7, placing it 8
 * units ahead (and 24 above) and giving it a horizontal velocity of 2 away from the facing direction.
 * Does nothing if the shared effect budget is exhausted.
 */
void spawnForwardEffect(struct Sprite *sprite, struct MotionState *motion) {
    void *effect = spawnBudgetedEffect(gMainWorkspace.spawnPool, 0x11B);
    s32 velocityX;
    u32 x;
    if (!effect) return;
    x = motion->x;
    if (sprite->flags & 0x10)
        *(u32 *)((u8 *)effect + 0x4C) = x + 0x80000;
    else
        *(u32 *)((u8 *)effect + 0x4C) = x + 0xFFF80000;
    *(u32 *)((u8 *)effect + 0x5C) = motion->y + 0xFFE80000;
    if (sprite->flags & 0x10) velocityX = 0x20000; else velocityX = 0xFFFE0000;
    *(u32 *)((u8 *)effect + 0x6C) = velocityX;
}
