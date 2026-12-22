extern void stepDelayTimer(void *, void *);
extern void sub_0806D588(void *, void *);
extern void sub_080C31E0(void *, void *);

struct S_02025368 {
    u8 _0[0x94];
    u16 unk94;
};

struct S_02025FF0 {
    u8 _0[0x10];
    s32 unk10;
    u8 _1[0x1728 - 0x14];
    u32 unk1728;
};

struct P2A { u8 pad[0x2A]; u8 f2A; };

extern struct S_02025368 gGameStatus;
extern struct S_02025FF0 gMainWorkspace;

/**
 * Per-frame update for a scripted entity: bumps the state timer, toggles the
 * sprite flip flag from that timer, refreshes the sprite's screen position,
 * switches the global mode when the tracked position enters a range, and
 * dispatches the entity's script step unless a global state id equals 0x10D.
 */
void updateEntityState(void *entity)
{
    u8 *self;
    u8 *state;
    u8 *sprite;
    u8 *position;
    struct S_02025368 *gameStatus;

    self = (u8 *)entity;
    state = *(u8 **)(self + 0x6C);
    sprite = *(u8 **)(self + 0x38);
    position = state + 4;
    gameStatus = &gGameStatus;

    *(s32 *)(position + 0x2C) = *(s32 *)(position + 0x2C) + 1;
    stepDelayTimer(state + 0x20, sprite);

    if (*(u32 *)(position + 0x2C) & 2)
        ((struct P2A *)sprite)->f2A |= 0x40;
    else
        ((struct P2A *)sprite)->f2A &= 0xBF;

    sub_0806D588(sprite, position);

    if ((u32)(gMainWorkspace.unk1728 + 0xFFC80000) <= 0x100000)
        gMainWorkspace.unk10 = 0x10;

    if (gameStatus->unk94 != 0x10D)
        sub_080C31E0(self, *(void **)(self + 0x24));
}
