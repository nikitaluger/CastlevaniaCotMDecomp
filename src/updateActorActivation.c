extern u32 nextRandomWord(void);
extern void setAnimationReq(void *, void *, void *, s32);
extern void copyPoseAttrs(void *, void *);
extern void sub_080C31E8(void *, void *, s32, void *);
extern void startScriptStep(void *, void *, void *);
extern void *gScriptStepCallbacks;
extern void *gScriptCmdCallbackTable;

struct MainWorkspace {
    u8 _0[0x174C];
    s32 cameraX;
    s32 cameraY;
};
extern struct MainWorkspace gMainWorkspace;

typedef struct ActorState {
    u8 pad0[0x4];
    u16 random;
    u8 pad6[0x4];
    u8 active;
} ActorState;
typedef struct ScriptStep {
    u8 pad0[0x19];
    u8 stepTime;
} ScriptStep;
typedef struct RenderPart {
    u8 pad0[0x2];
    u8 param2;
} RenderPart;

/* Activates an in-range actor: clears its script step timer, moves it up
 * 16 pixels, plays its pose animation and installs a timer callback. */
void updateActorActivation(u8 *actor)
{
    u8 *self;
    u16 *sprite;
    u8 *work;
    u8 *animTrack;
    ActorState *state;
    s32 onScreenY;
    s32 onScreenX;
    ScriptStep *stepA;
    RenderPart *part;
    ScriptStep *stepB;

    self = actor;
    onScreenY = 0;
    onScreenX = 0;
    sprite = *(u16 **)(self + 0x38);
    work = *(u8 **)(self + 0x3c);
    animTrack = (void *) ((0x34) + (s32) work);
    state = (void *) ((0x48) + (s32) work);

    if (*(u8 *)(self + 0x6c) != 0) {
        s32 zero = 0;
        void *callback;
        *(u32 *)state = *(u32 *)(work + 0xc);
        state->random = (u16)nextRandomWord();
        stepA = (void *) (((*(s16 *)(self + 0x22) * 2)) + (s32) self);
        stepA->stepTime = zero;
        callback = &gScriptStepCallbacks;
        sub_080C31E8(self + 0x18, self + 0x22, 2, *(void **)callback);
        return;
    }
    {
        if (gMainWorkspace.cameraY > *(s32 *)(work + 0xc) - 0x280000 && gMainWorkspace.cameraY < *(s32 *)(work + 0xc) + 0x100000)
            onScreenY = 1;
    }
    if (sprite[1] & 0x10) {
        s32 cameraX = gMainWorkspace.cameraX;
        s32 objX = *(s32 *)(work + 8);
        if (cameraX > objX && cameraX < objX + 0x600000)
            onScreenX = 1;
    } else {
        s32 cameraX = gMainWorkspace.cameraX;
        s32 objX = *(s32 *)(work + 8);
        if (cameraX < objX && cameraX > objX - 0x600000)
            onScreenX = 1;
    }
    if (onScreenY == 0 || onScreenX == 0)
        return;
    {
        s32 zero = 0;
        void *callback;
        state->active = 1;
        *(u32 *)(work + 0xc) = *(u32 *)(work + 0xc) - 0x100000;
        setAnimationReq((void *)sprite, (void *)animTrack, (void *)state, 2);
        copyPoseAttrs(*(void **)(work + 0x28), POSE_ATTR_DEFAULT);
        part = *(u8 **)(work + 0x28);
        part->param2 = 8;
        *(u32 *)(work + 0x10) = (u32)(s8)(*(s8 *)(self + 0x70)) * 0x6000;
        *(u32 *)(work + 0x14) = (u32)-0xC000;
        stepB = (void *) (((*(s16 *)(self + 0x22) * 2)) + (s32) self);
        stepB->stepTime = zero;
        callback = &gScriptCmdCallbackTable;
        startScriptStep(self + 0x18, self + 0x22, *(void **)callback);
    }
}
