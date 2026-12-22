struct S_02025FF0 {
    u8 _0[0x10];
    s32 field10;
    u8 _1[0x14ED - 0x14];
    u8 field14ED;
    u8 _2[0x173A - 0x14EE];
    u8 state173A;
    u8 _3[0x18C2 - 0x173B];
    u16 spriteIndex;
};
extern struct S_02025FF0 gMainWorkspace;
extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void stepDelayTimer(void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern void _call_via_r1(void *, s32);

/**
 * Per-frame update for a moving entity: while an area special-behavior mode owns it, it just
 * dispatches the entity's callback; otherwise it applies the motion delta to the sprite, copies in the
 * current sprite index, ticks the motion timer (dispatching the callback when it expires), refreshes
 * the screen position, and dispatches the callback for certain area states.
 */
void updateMovingEntity(u8 *entity) {
    u8 *motion;
    u8 *position;
    u8 *sprite;
    struct S_02025FF0 *workspace;
    motion = *(u8 **)(entity + 0x6C);
    position = motion + 4;
    sprite = *(u8 **)(entity + 0x38);
    if (applyAreaSpecialBehavior(entity, sprite, position) > 0) {
        _call_via_r1(entity, *(s32 *)(entity + 0x24));
        return;
    }
    *(s32 *)(sprite + 0x18) = *(s32 *)(sprite + 0x18) + *(s32 *)(position + 0x0C);
    workspace = &gMainWorkspace;
    { u16 spriteIndex = gMainWorkspace.spriteIndex; *(u16 *)sprite = spriteIndex; }
    {
        s32 timer = *(s32 *)(position + 0x10) - 1;
        *(s32 *)(position + 0x10) = timer;
        if (timer == 0) {
            _call_via_r1(entity, *(s32 *)(entity + 0x24));
            return;
        }
    }
    stepDelayTimer(motion + 0x20, sprite);
    {
        s32 screenY = *(s32 *)(sprite + 0x18);
        setSpriteScreenPosition(sprite, position);
        *(s32 *)(sprite + 0x18) = screenY;
    }
    if (workspace->state173A == 0x1C || (workspace->field14ED == 0 && workspace->field10 != 0)) {
        _call_via_r1(entity, *(s32 *)(entity + 0x24));
    }
}
