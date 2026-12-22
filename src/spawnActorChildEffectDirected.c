extern void *allocEffectPart(void);
extern void cleanupFailedEffectSpawn(void *entity);
extern s16 scalePercentSaturate16(u16, s32);
extern void startEffectTimer(void *timer, s32 handler, s32 data);
extern void sub_080C31E0(void *a, s32 b);
extern void invokeScriptStep(void *a, void *b, s32 c);
extern void releaseActorEffectParts(void);
extern void setDirectionVector(void *, u8);
extern s32 sub_08016A2C(void);

struct GroupPart {
    u8 _0;
    u8 variant;
    u8 layer;
    u8 priority;
    u16 gfxIndex;
    u16 width;
    u16 height;
    u16 anim0;
    u16 anim1;
    u16 anim;
    u32 owner;
    u8 _14[2];
    u16 attr16;
    u16 attr18;
};

struct GroupState {
    s32 x;
    s32 y;
    s32 velX;
    s32 velY;
    u8 _10[0x18 - 0x10];
    u32 savedHandler;
    u8 _1C[0x2C - 0x1C];
    struct GroupPart *part;
    u32 unused30, unused34, unused38, unused3C;
    s32 field40;
    u8 flipByte;
    u8 byte45;
    u8 _46[0x48 - 0x46];
    s32 field48;
    s32 field4C;
    u8 byte50;
    u8 _51[0x54 - 0x51];
    s32 field54;
    s32 field58;
};

struct GroupWorkspace {
    u8 _0[0x1510];
    u8 variantFlag;
    u8 _2[0x1728 - 0x1511];
    s32 worldX;
    s32 worldY;
    u8 _3[0x1740 - 0x1730];
    u32 mode;
};
extern struct GroupWorkspace gMainWorkspace;
extern u8 gGameStatus[];

/**
 * Spawns the actor's child effect part, fills it from game status, positions it
 * at the actor's world coordinates with flip- and mode-dependent offsets,
 * applies a direction vector and a queued sub-object, then advances and
 * dispatches the actor's current script step. On allocation failure the failed
 * spawn is cleaned up instead.
 */
void spawnActorChildEffectDirected(u8 *entity) {
    u8 *parent = *(u8 **)(entity + 0x6C);
    struct GroupState *state = (struct GroupState *)(parent + 4);
    u8 *sprite = *(u8 **)(entity + 0x38);
    struct GroupState *posState = state;
    u8 *gameStatus = gGameStatus;
    struct GroupPart *part = allocEffectPart();
    u16 flip;
    u8 *scriptPtr;

    state->part = part;
    if (part == NULL) {
        cleanupFailedEffectSpawn(entity);
        return;
    }
    state->unused30 = 0;
    state->unused34 = 0;
    state->unused38 = 0;
    state->unused3C = 0;

    part->variant = gMainWorkspace.variantFlag & 1;
    state->part->layer = 2;
    state->part->priority = 8;
    state->part->gfxIndex = gameStatus[0xC1 << 2];
    state->part->width = 4;
    state->part->height = 4;
    state->part->anim0 = 0;
    state->part->anim1 = 0;
    state->part->anim = scalePercentSaturate16(*(u16 *)(gameStatus + 0x2E2), 0x32);
    state->part->attr16 = 5;
    state->part->attr18 = 0x50;
    state->part->owner = (u32)sprite;

    state->savedHandler = *(u32 *)(entity + 0x24);
    *(u32 *)(entity + 0x24) = (u32)releaseActorEffectParts;
    *(u32 *)(sprite + 0x24) = 0x084D473C;

    startEffectTimer(parent + 0x20, 0, 0x084D4774);

    {
        s32 baseX = gMainWorkspace.worldX;
        flip = *(u16 *)(sprite + 2) & 0x10;
        if (flip) {
            baseX += 0xFFF40000;
        } else {
            baseX += 0xC0000;
        }
        posState->x = baseX;
    }
    {
        s32 baseY;
        u32 mode;
        baseY = gMainWorkspace.worldY;
        posState->y = baseY;
        mode = *(u32 *)((u8 *)&gMainWorkspace.worldY + 0x14);
        switch (mode) {
        case 1:
            posState->y = baseY + 0xFFEC0000;
            break;
        case 2:
            posState->y = baseY + 0xFFF60000;
            break;
        case 0:
            posState->y = baseY + 0xFFEC0000;
            break;
        }
    }
    state->field40 = 0x40000;
    {
        flip = *(u16 *)(sprite + 2) & 0x10;
        state->flipByte = flip ? 0x80 : 0;
        state->field54 = state->flipByte;
        state->field58 = state->flipByte;
    }
    state->byte45 = 4;
    setDirectionVector(posState, state->flipByte);
    {
        s32 poolEntry = sub_08016A2C();
        if (poolEntry == 0) {
            state->field48 = 0x101;
        } else {
            state->field48 = 0;
            state->field4C = poolEntry;
            state->byte50 = *(u8 *)((u8 *)poolEntry + 1);
        }
    }

    *((u8 *)((s16)*(s16 *)(entity + 0x22) * 2 + (u32)entity) + 0x19) = 0;
    {
        s32 *cmdTable = (s32 *)0x08671BB0;
        scriptPtr = entity + 0x18;
        invokeScriptStep(scriptPtr, entity + 0x22, *cmdTable);
    }
    {
        u8 *entryPtr = (u8 *)((s16)*(s16 *)(entity + 0x22) * 2 + (u32)entity);
        *(u8 *)(entryPtr + 0x19) = (u8)(*(u8 *)(entryPtr + 0x19) + 1);
    }
    {
        u8 *entryPtr = scriptPtr + (s16)*(s16 *)(entity + 0x22) * 2;
        sub_080C31E0(entity, *(u32 *)((u32)(*entryPtr) * 4 + *(u32 *)(entity + 0x14)));
    }
}
