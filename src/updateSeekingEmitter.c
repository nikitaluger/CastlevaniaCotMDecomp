struct State2C {
    u8 _0[0x14];
    u16 flags;
};
struct State4C {
    u8 _0[0x01];
    u8 byte1;
    u8 _2[0x0C - 0x02];
    s32 fC;
    s32 f10;
};
struct GroupState {
    s32 x;
    s32 y;
    s32 velX;
    s32 velY;
    u8 _10[0x2C - 0x10];
    struct State2C *field2C;
    u8 _30[0x40 - 0x30];
    s32 field40;
    u8 field44;
    u8 _45[0x48 - 0x45];
    s32 field48;
    struct State4C *field4C;
    u8 _50[0x54 - 0x50];
    s32 field54;
    s32 field58;
};
struct D_02025FF0_S {
    u8 _0[0x14ED];
    u8 f14ED;
    u8 _1[0x173A - 0x14EE];
    u8 f173A;
    u8 _2[0x18C2 - 0x173B];
    u16 f18C2;
};
extern struct D_02025FF0_S D_02025FF0;
void sub_08003740(void *, u16 *);
void sub_0806D2F8(void *, u16 *);
s32 sub_0806D518(void *, u16 *, struct GroupState *);
void sub_0806D588(u16 *, struct GroupState *);
void sub_0806E114(s32, s32, s32, s32);
void sub_080722E0(struct GroupState *, u8);
void sub_08072334(struct GroupState *, s32, s32, s32 *);
void spawnEffectAt(s32, s32, s32);
void sub_080C31E0(void *, s32);

/**
 * Updates a seeking emitter entity: checks cull state, advances its timers/targeting fields, adjusts
 * acceleration toward current facing, integrates velocity into position, spawns periodic effects and
 * handles end-of-life/global state transitions.
 */
void updateSeekingEmitter(void *entityPtr) {
    u8 *entity = entityPtr;
    u8 *group = *(u8 **)(entity + 0x6C);
    struct GroupState *state = (struct GroupState *)(group + 4);
    u16 *sprite = *(u16 **)(entity + 0x38);
    struct GroupState *statePos = state;
    s32 field48;
    s32 field48Next;
    s32 field40Up;
    s32 field40Down;
    s32 dx;
    s32 dy;
    s32 newX;
    s32 newY;

    if (sub_0806D518(entity, sprite, statePos) != 0) {
        return;
    }
    field48 = statePos->field48;
    if (field48 <= 0xFF && statePos->field4C->byte1 != *(u8 *)(group + 0x54)) {
        statePos->field48 = field48 + 0x100;
    }
    state->field58 = state->field54;
    state->field54 = state->field44;
    field48Next = state->field48 + 1;
    state->field48 = field48Next;
    if (field48Next <= 0xFF) {
        sub_08072334(statePos, state->field4C->fC, state->field4C->f10, &state->field40);
    }
    if (state->field54 == state->field44 || state->field58 == state->field44) {
        field40Up = state->field40 + 0x4000;
        state->field40 = field40Up;
        if (field40Up > 0x80000) {
            state->field40 = 0x80000;
        }
    } else {
        field40Down = state->field40 + 0xFFFFC000;
        state->field40 = field40Down;
        if (field40Down <= 0x3FFF) {
            state->field40 = 0x4000;
        }
    }
    sub_080722E0(statePos, state->field44);
    dx = statePos->velX * (state->field40 >> 8);
    if (dx < 0) {
        dx += 0xFF;
    }
    newX = statePos->x + (dx >> 8);
    statePos->x = newX;
    dy = statePos->velY * (state->field40 >> 8);
    if (dy < 0) {
        dy += 0xFF;
    }
    newY = statePos->y + (dy >> 8);
    statePos->y = newY;
    if (state->field2C->flags & 1 && !(state->field2C->flags & 2)) {
        spawnEffectAt(newX, newY, 0);
    }
    state->field2C->flags = 0;
    *sprite = D_02025FF0.f18C2;
    if (!(state->field48 & 3)) {
        sub_0806E114(*(s32 *)(entity + 0x28), 0xA, statePos->x, statePos->y);
    }
    sub_08003740((u8 *)state + 0x1C, sprite);
    sub_0806D588(sprite, statePos);
    if (D_02025FF0.f173A == 0x1C || (D_02025FF0.f14ED == 0 && *(s32 *)((u8 *)&D_02025FF0 + 0x10) != 0)) {
        sub_080C31E0(entity, *(s32 *)(entity + 0x24));
        return;
    }
    sub_0806D2F8(entity, sprite);
}
