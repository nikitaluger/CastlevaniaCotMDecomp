extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *);
extern s16 scalePercentSaturate16(u16, s32);
extern void startEffectTimer(void *, s32, void *);
extern void sub_080C31E0(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern void setDirectionVector(void *, u8);
extern void playSound(s32);

#define GROUP_ANIM_DATA 0x084E4850
#define GROUP_TIMER_DATA 0x084E48D8
#define GROUP_SFX 0x144

struct S_02025FF0 {
    u8 _0[0x1510];
    u8 b1510;
};
extern struct S_02025FF0 gMainWorkspace;
extern u8 gPlayerWorldXOffset;
extern u8 gGameStatus[];

struct EffectPart {
    u8 mode;
    u8 color;
    u8 param2;
    u8 param3;
    u16 p0;
    u16 p1;
    u16 p2;
    u16 p3;
    u16 p4;
    u16 scaled;
    u32 sprite;
    u8 _14[2];
    u16 p5;
    u16 timer;
};

struct GroupState {
    u8 _0[4];
    u32 y;
    u32 vx;
    u32 vy;
    u8 _1[0x14 - 0x10];
    u32 spinTime;
    u32 updateFn;
    u8 _2[0x2C - 0x1C];
    struct EffectPart *part;
    u32 part2;
    u32 part3;
    u32 part4;
    u32 part5;
    u32 spin;
    u8 _3[0x48 - 0x44];
    u32 radius;
    u8 _4[0x54 - 0x4C];
    u32 angle;
};

void sub_0807CD70(u8 *entity) {
    u8 *parent = *(u8 **)(entity + 0x6C);
    u8 *sprite = *(u8 **)(entity + 0x38);
    struct GroupState *state = (struct GroupState *)(parent + 4);
    u8 *status = gGameStatus;
    struct EffectPart *part = allocEffectPart();
    u16 scale;
    s32 *cmdTable;
    u8 *script;

    state->part = part;
    if (part == NULL) {
        cleanupFailedEffectSpawn(entity);
        return;
    }
    state->part2 = 0;
    state->part3 = 0;
    state->part4 = 0;
    state->part5 = 0;

    part->color = gMainWorkspace.b1510 & 1;
    state->part->param2 = 2;
    state->part->param3 = 8;
    state->part->p0 = status[0xC1 << 2];
    state->part->p1 = 1;
    state->part->p2 = 1;
    state->part->p3 = 0;
    state->part->p4 = 0;
    state->part->scaled = scalePercentSaturate16(*(u16 *)(status + 0x2E2), 0x4D);
    state->part->p5 = 0x1E;
    state->part->timer = 0x61;
    state->part->sprite = (u32)sprite;

    state->updateFn = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = 0x0808449D;

    scale = 0x400;
    *(u16 *)(sprite + 4) = scale;
    *(u16 *)(sprite + 6) = scale;
    *(u16 *)(sprite + 8) = 0;
    *(u32 *)(sprite + 0x24) = GROUP_ANIM_DATA;

    startEffectTimer(parent + 0x20, 0, (void *)GROUP_TIMER_DATA);

    *(u32 *)(parent + 4) = *(u32 *)(entity + 0x7C);
    state->y = *(u32 *)(entity + 0x8C);
    if (*(s32 *)(parent + 4) > *(s32 *)((u8 *)&gMainWorkspace + (u32)&gPlayerWorldXOffset)) {
        *(u16 *)(sprite + 2) |= 0x10;
        *(u32 *)(parent + 4) += (u32)0xFFF60000;
        state->vx = (u32)0xFFFD0000;
    } else {
        *(u16 *)(sprite + 2) &= 0xFFEF;
        *(u32 *)(parent + 4) += 0xA0000;
        state->vx = 0x30000;
    }
    state->vy = 0xFFFC0000;

    *((u8 *)((s16)*(s16 *)(entity + 0x22) * 2 + (u32)entity) + 0x19) = 0;
    cmdTable = (s32 *)0x08671BB0;
    script = entity + 0x18;
    invokeScriptStep(script, entity + 0x22, *cmdTable);
    {
        u8 *p = (u8 *)((s16)*(s16 *)(entity + 0x22) * 2 + (u32)entity);
        *(u8 *)(p + 0x19) = (u8)(*(u8 *)(p + 0x19) + 1);
    }
    {
        u8 *p = script + (s16)*(s16 *)(entity + 0x22) * 2;
        sub_080C31E0(entity, *(void **)((u32)(*p) * 4 + *(u32 *)(entity + 0x14)));
    }
}
