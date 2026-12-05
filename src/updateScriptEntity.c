/* World-space component at +0x3C: 16.16 coordinate and its velocity. */
struct PatrolActor {
    u8 _0[0x0C];
    s32 pos;
    u8 _10[4];
    s32 vel;
    u8 _18[0x34 - 0x18];
};

/* A scripted entity: sprite/world links, step pointer, patrol state. */
struct ScriptEntity {
    u8 _0[0x14];
    void *callbacks;
    u8 _18[0x22 - 0x18];
    s16 stepIndex;
    u8 _24[0x38 - 0x24];
    void *sprite;
    struct PatrolActor *actor;
    u8 _40[0x4C - 0x40];
    u8 patrolIndex;
    u8 _4D[0x54 - 0x4D];
    u8 mode;
    s8 direction;
};

/* A script-step slot: per-step execution counter lives at +0x19. */
struct ScriptStep { u8 _0[0x19]; u8 counter; };

extern u8 gPatrolBoundsTable[];
extern void *gScriptCmdCallbackTable;

extern void stepAnimationTrack(void *, void *);
extern void advanceMotion(void *, s32);
extern void sub_080C31E0(void *, void *);
extern void startScriptStep(void *, void *, void *);

/* One tick of a scripted entity: advance its animation, then either dispatch
 * the current script step or patrol between bounds from gPatrolBoundsTable, flipping
 * direction at the ends and integrating the actor's motion. */
/* One tick of a scripted entity: advance its animation track; in script mode reset the current step's counter and run its handler via the command callback table; in patrol mode integrate motion between this patrol entry's min/max bounds, reversing direction at each end. */ void updateScriptEntity(struct ScriptEntity *entity) {
    void *sprite = entity->sprite;
    struct PatrolActor *actor = entity->actor;
    u8 *patrolTable;
    s8 direction;
    s32 dirWide;
    u8 cmd;
    void *handler;
    u8 *script;
    s8 *directionPtr;
    u8 *patrolIndexPtr;
    s32 *speedPtr;
    s32 *boundPtr;
    s8 newDir;
    u32 entryOffset;
    u8 *tableBase;

    stepAnimationTrack(sprite, (u8 *)actor + 0x34);

    if (entity->mode != 0) {
        ((struct ScriptStep *)((u8 *)entity + entity->stepIndex * 2))->counter = 0;
        {
            void **cbTable = &gScriptCmdCallbackTable;
            u8 *scriptEnd;
            script = (u8 *)entity + 0x18;
            scriptEnd = (u8 *)entity + 0x22;
            startScriptStep(script, scriptEnd, *cbTable);
        }
        ((struct ScriptStep *)((u8 *)entity + entity->stepIndex * 2))->counter++;
        script += entity->stepIndex * 2;
        cmd = *script;
        handler = *(void **)((u8 *)entity->callbacks + cmd * 4);
        sub_080C31E0(entity, handler);
        return;
    }

    directionPtr = (s8 *)entity + 0x58;
    dirWide = *directionPtr;
    patrolTable = gPatrolBoundsTable;
    patrolIndexPtr = (u8 *)entity + 0x4C;
    entryOffset = *patrolIndexPtr * 3;
    entryOffset <<= 2;
    tableBase = (u8 *)(patrolTable + 8);
    speedPtr = (s32 *)tableBase;
    actor->vel = dirWide * *(s32 *)((u8 *)speedPtr + entryOffset);
    advanceMotion(actor, 0);
    direction = *directionPtr;
    if (direction == -1) goto neg;
    if (direction != 1) goto end;
    entryOffset = *patrolIndexPtr * 3;
    entryOffset <<= 2;
    tableBase = (u8 *)(patrolTable + 4);
    boundPtr = (s32 *)tableBase;
    if (actor->pos > *(s32 *)((u8 *)boundPtr + entryOffset)) {
        newDir = -1;
        goto store;
    }
    goto end;
neg:
    if (actor->pos < *(s32 *)(patrolTable + *patrolIndexPtr * 12)) {
        newDir = 1;
        goto store;
    }
    goto end;
store:
    *directionPtr = newDir;
end:
    return;
}
