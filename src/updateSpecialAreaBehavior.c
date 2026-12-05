extern u8 gMainWorkspace[];

extern s32 applyAreaSpecialBehavior(void *, void *, void *);
extern void *spawnEntity(s32, s32, s32, s32);
extern void stepDelayTimer(void *, void *);
extern void playSound(s32);
extern void _call_via_r1(void *, void *);

/* Decrement the entity's area-special-behavior timer, spawn a particle every 4 ticks, play a sound every 12 ticks, and invoke the entity callback when the timer expires or the area state demands it. */ void updateSpecialAreaBehavior(void *entity) {
    u8 *e;
    u8 *vec;
    u8 *target;
    u8 *vec2;
    u32 offset;
    void *spawned;

    e = (u8 *)entity;
    vec = *(u8 **)(e + 0x6C) + 4;
    target = *(u8 **)(e + 0x38);
    vec2 = vec;

    if (applyAreaSpecialBehavior(e, target, vec2) > 0) {
        _call_via_r1(e, *(void **)(e + 0x24));
        return;
    }

    *(s32 *)(vec2 + 0x10) -= 1;
    *(s32 *)(target + 0x14) += 0xFFFF0000;
    *(s32 *)(target + 0x18) += 0xFFFF0000;

    if ((*(s32 *)(vec2 + 0x10) & 3) == 0) {
        spawned = spawnEntity(*(s32 *)(e + 0x28), 0x71, 0x0A, 0x12);
        if (spawned != NULL)
            *(s32 *)((u8 *)spawned + 0x9C) = *(s32 *)(vec2 + 0x10) >> 2;
    }

    if (*(s32 *)(vec2 + 0x10) == 0) {
        _call_via_r1(e, *(void **)(e + 0x24));
        return;
    }

    offset = 0x18C2;
    *(u16 *)target = *(u16 *)(gMainWorkspace + offset);
    stepDelayTimer(vec + 0x1C, target);

    *(s32 *)(vec2 + 0x14) -= 1;
    if (*(s32 *)(vec2 + 0x14) == 0) {
        playSound(0x161);
        *(s32 *)(vec2 + 0x14) = 0x0C;
    }

    offset = 0x173A;
    if (*(u8 *)(gMainWorkspace + offset) == 0x1C)
        goto call;
    offset = 0x14ED;
    if (*(u8 *)(gMainWorkspace + offset) != 0)
        return;
    if (*(u32 *)(gMainWorkspace + 0x10) == 0)
        return;
call:
    _call_via_r1(e, *(void **)(e + 0x24));
}
