extern void setAnimationFrame(s32, void *, u16, u8);
extern void _call_via_r1(void *, void *);
extern void *spawnBudgetedEffect(s32, s32);
extern s32 randomSignedOffset(s32);
extern s32 scaleByRandom(s32);
extern u8 gMainWorkspace[];

/* Periodically spawn a budgeted effect at a jittered position with randomized
 * lifetime and rotation, then advance the owner's animation. */
void spawnJitteredEffect(void *self) {
    void *owner;
    u8 *logic;
    u8 *anim;
    u8 *state;
    u8 *effect;
    s32 span;
    s32 offset;
    s32 lifetime;
    s32 __repair_phase_v_4;
    s32 jitter;
    s32 parentOffset;
    s32 hoisted_const;

    owner = *(void **)((u8 *)self + 0x38);
    logic = *(u8 **)((u8 *)self + 0x3C);
    anim = logic + 0x34;
    state = logic + 0x48;
    *(s32 *)(logic + 0x14) = 0;
    *(s32 *)(logic + 0x10) = 0;
    setAnimationFrame((s32)owner, anim, 0x19, 0);
    if (anim[0] & 2) {
        _call_via_r1(self, *(void **)((u8 *)self + 0x24));
        return;
    }
    if (--*(s32 *)(state + 8) < 0) {
        *(s32 *)(state + 8) = 0;
        return;
    }
    parentOffset = 0x1870;
    effect = spawnBudgetedEffect(*(s32 *)((u8 *)gMainWorkspace + parentOffset), 0x9A);
    if (effect == 0) {
        return;
    }

    jitter = randomSignedOffset(10);
    span = *(s32 *)(logic + 8);
    if (span < 0) {
        span += 0xFFFF;
    }
    offset = (span >> 16) + jitter;
    *(s16 *)(effect + 0x4C) = (s16)offset;

    jitter = randomSignedOffset(10);
    span = *(s32 *)(logic + 0xC);
    if (span < 0) {
        span += 0xFFFF;
    }
    __repair_phase_v_4 = (span >> 16) + jitter;
    *(s16 *)(effect + 0x54) = (s16)__repair_phase_v_4;

    if (*(u16 *)((u8 *)self + 0x5C) & 2) {
        lifetime = *(s32 *)(state + 8) - 1;
    } else {
        lifetime = *(s32 *)(state + 8) - 2;
    }
    *(s32 *)(effect + 0x6C) = lifetime << 15;
    *(s32 *)(effect + 0x7C) = 0x8000 - scaleByRandom(0x80 << 10);

    hoisted_const = 1;
    switch (*(s32 *)(state + 8) % 2) {
    case 0:
        *(u16 *)(effect + 0x5C) = (0x80 << 1) + (hoisted_const - 1);
        break;
    case 1:
        *(u16 *)(effect + 0x5C) = (0x80 << 2) + (hoisted_const - 1);
        break;
    }
}
