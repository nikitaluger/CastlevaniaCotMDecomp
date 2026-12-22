#define PATH_FRAME_BYTES 0x2A
#define PATH_FRAME_TABLE 0x080CED8A
#define PATH_SPRITE_SHOW_MASK 0xBF
#define PATH_SPRITE_HIDE_BIT 0x40
#define PATH_STEP_WRAP 0x15
void setObjectAnimationFrame(void *, void *, s16, s32);
void stepAnimationTrack(void *, void *);
void setSpritePoseAttrs(void *, void *);
void copyBytes(void *, void *, u32);
void invokeScriptStep(void *, void *, s32);
extern s32 gPathVelocityTable[];

struct PathSpriteFlags { u8 pad[0x2A]; u8 flags; };

void updatePathFollowingEntity(void *entity) {
    s16 frameSeq[PATH_FRAME_BYTES / 2];
    void *state;
    void *sprite;
    void *animTrack;
    u8 *step;
    s32 *velTable;
    s32 *velTableNext;
    s32 *scriptFunc;
    u8 active;
    u32 nextStep;
    s32 newVel;
    u32 zero;
    s32 index;
    s32 offset;

    sprite = *(void **)((u8 *)entity + 0x38);
    state = *(void **)((u8 *)entity + 0x3C);
    animTrack = (u8 *)state + 0x34;
    step = (u8 *)state + 0x48;
    copyBytes(frameSeq, (void *)PATH_FRAME_TABLE, PATH_FRAME_BYTES);
    active = *(u8 *)((u8 *)entity + 0x7C);
    if (active == 0) {
        *(u8 *)(*(void **)((u8 *)state + 0x28) + 1) = active;
        *(u8 *)((u8 *)sprite + 0x2A) = (u8)(*(u8 *)((u8 *)sprite + 0x2A) & PATH_SPRITE_SHOW_MASK);
        return;
    }
    *(u8 *)(*(void **)((u8 *)state + 0x28) + 1) = 1;
    ((struct PathSpriteFlags *)sprite)->flags |= PATH_SPRITE_HIDE_BIT;
    *(u16 *)sprite = *(u16 *)((u8 *)entity + 0x6C);
    *(u16 *)((u8 *)sprite + 0x02) = *(u16 *)((u8 *)entity + 0x74);
    if (*(u8 *)((u8 *)entity + 0x84) == 0) {
        newVel = *(s32 *)((u8 *)entity + 0x4C) + gPathVelocityTable[*step * 2];
    } else {
        newVel = *(s32 *)((u8 *)entity + 0x4C) - gPathVelocityTable[*step * 2];
    }
    *(s32 *)((u8 *)state + 0x08) = newVel;
    velTable = gPathVelocityTable;
    index = *step * 2;
    offset = index * 4;
    velTableNext = velTable + 1;
    *(s32 *)((u8 *)state + 0x0C) = *(s32 *)((u8 *)entity + 0x5C) + *(s32 *)((u8 *)velTableNext + offset);
    setObjectAnimationFrame(sprite, animTrack, frameSeq[*step], 0);
    stepAnimationTrack(sprite, animTrack);
    setSpritePoseAttrs(sprite, state);
    nextStep = *step + 1;
    zero = 0;
    *step = nextStep;
    if ((u8)nextStep == PATH_STEP_WRAP) {
        *(u8 *)(*(void **)((u8 *)state + 0x28) + 1) = zero;
        *step = zero;
        *(u8 *)((u32)(*(s16 *)((u8 *)entity + 0x22)) * 2 + (u32)entity + 0x19) = zero;
        scriptFunc = (s32 *)MAIN_OBJ_TIMER_CALLBACK_TABLE;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *scriptFunc);
    }
}
