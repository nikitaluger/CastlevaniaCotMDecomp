extern u8 gMainWorkspace[];
extern void *gScriptStepCallbacks;
extern u8 D_084E57B4[];

s32 applyAreaEffectBehavior(void *, void *, void *);
void startEffectTimer(void *, u8, void *);
s32 stepDelayTimer(void *, s32);
void setSpriteScreenPosition(void *, void *);
void *spawnVariant2Effect(s32, s32, u16);
void sub_080C31E8(void *, void *, s32, void *);
void _call_via_r1(void *, void *);

struct SpriteState {
    u16 field0;
    u8 pad[0x12];
    s32 x;
    s32 y;
};

struct MoveState {
    s32 field0;
    s32 x;
    s32 y;
    s32 vx;
    s32 vy;
    s32 count;
    s32 field18;
    s32 field1C;
    u8 timer[0x10];
};

void sub_0807D548(void *entity)
{
    u8 *self = (u8 *)entity;
    struct MoveState *m = *(struct MoveState **)(self + 0x6C);
    struct SpriteState *spr = *(struct SpriteState **)(self + 0x38);
    s32 *pos = &m->x;
    u8 *temp;
    s32 temp2;

    if (applyAreaEffectBehavior(self, spr, pos) != 0)
        return;

    pos[4]++;
    m->x += pos[2];
    m->y += pos[3];
    {
        u8 *workspace = gMainWorkspace;
        *(u16 *)spr = *(u16 *)(workspace + 0x18C2);
    }

    if (pos[2] >= 0) {
        if (spr->x > 0xE80000)
        goto clamp;
    } else {
        if (spr->x <= 0xFFFFF)
            goto clamp;
    }

    if (pos[3] >= 0) {
        if (spr->y > 0x900000)
        goto clamp;
    } else {
        if (spr->y <= 0xFFFFF)
            goto clamp;
    }

    goto after;

clamp:
    startEffectTimer((u8 *)pos + 0x1C, 0, D_084E57B4);
    temp2 = (s32)*(s16 *)(self + 0x22);
    temp = self + 0x19;
    *(u8 *)(temp + temp2 * 2) = 0;
    sub_080C31E8(self + 0x18, self + 0x22, 2, gScriptStepCallbacks);
after:
    stepDelayTimer((u8 *)pos + 0x1C, (s32)spr);
    setSpriteScreenPosition(spr, pos);
    {
        u8 *workspace = gMainWorkspace;
        if (*(u8 *)(workspace + 0x14ED) != 0x84) {
            spawnVariant2Effect(pos[0], pos[1], 0);
            _call_via_r1(self, *(void **)(self + 0x24));
        }
    }
}
