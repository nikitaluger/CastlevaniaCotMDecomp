void advanceMotion(void *, s32);
void stepAnimationTrack(void *, void *);
void applySpritePose(void *, void *);
void invokeScriptStep(void *, void *, u32);

struct S_02025FF0_172C {
    u8 pad[0x172C];
    u32 v172C;
};
extern struct S_02025FF0_172C gMainWorkspace;
extern u32 gScriptCallbackTable;

/* Integrates the entity's motion, refreshes its sprite animation and sound,
 * then, once it passes the Y threshold, doubles its horizontal velocity and
 * advances the script step. */
/**
 * Steps an entity's motion for one frame: integrates its position, advances its sprite animation and
 * applies the matching pose, then once its Y position crosses the level threshold doubles its
 * horizontal velocity and runs the current script callback.
 */
void stepEntityMotion(void *entity) {
    void *sprite;
    void *motion;
    void *track;
    u32 *handler;

    sprite = *(void **)((u8 *)entity + 0x38);
    motion = *(void **)((u8 *)entity + 0x3C);
    track = (u8 *)motion + 0x34;
    advanceMotion(motion, 0);
    stepAnimationTrack(sprite, track);
    applySpritePose(motion, sprite);
    if (*(s32 *)((u8 *)motion + 0xC) > (s32)(gMainWorkspace.v172C + 0xFFE50000)) {
        *(s32 *)((u8 *)motion + 0x10) <<= 1;
        *(u8 *)((u8 *)entity + *(s16 *)((u8 *)entity + 0x22) * 2 + 0x19) = 0;
        handler = &gScriptCallbackTable;
        invokeScriptStep((u8 *)entity + 0x18, (u8 *)entity + 0x22, *handler);
    }
}
