extern s32 stepDelayTimer(void *, s32);
extern void startEffectTimer(void *, s32, void *);
extern void playSound(s32);
extern s32 getTileTerrainB(s32, s32, s32);
extern void cullOffscreenEntity(void *, s32);
extern s32 checkGlobalStateChange(void *, s32, void *);
extern void setSpriteScreenPosition(s32, void *);
extern void spawnPendingEffect(void *, void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern u8 gMainWorkspace[];
extern u8 gTilemapPages[];

/* Motion state at work + 4: position, velocity, timers and the sprite record
 * the effect drives. */
typedef struct EntityMotion {
    s32 x;          /* +0x00 */
    s32 y;          /* +0x04 */
    u32 unk08;      /* +0x08 */
    s32 vy;         /* +0x0C */
    s32 lifeTimer;  /* +0x10 */
    s32 soundTimer; /* +0x14 */
    u8 pad18[0x24];
    void *sprite;   /* +0x3C */
    u8 pad40[8];
    s32 gravity;    /* +0x48 */
} EntityMotion;

/*
 * Per-frame update of a kind-8 effect entity: honours global pause/exit
 * requests, spawns the pending effect, applies gravity and stops the fall on
 * the first solid tile, keeps the sprite positioned on screen, restarts the
 * effect animation when its timer expires, plays a ticking sound every 15
 * frames and culls the entity once it leaves the screen.
 */
void updateKind8Effect(void *arg0v)
{
    u8 *entity = (u8 *)arg0v;
    s32 spriteFieldC;
    u8 *work = *((u8 **)(entity + 0x6C));
    u8 *motionBytes = work + 4;
    s32 sprite = *((s32 *)(entity + 0x38));
    EntityMotion *motion = (EntityMotion *)motionBytes;
    u8 *timer;
    u8 *pageBase;
    u8 *pagePtr;
    s32 gravity;
    s32 timerStatus;
    u16 terrain;
    s32 tmp;
    s32 terrainHit;
    u32 off;

    if (checkGlobalStateChange(entity, sprite, motion) != 0)
        return;
    spawnPendingEffect(entity, motion, motion);
    gravity = motion->gravity;
    timer = work + 0x30;
    spriteFieldC = 0xFFFA;
    if (gravity != 0) {
        s32 velocity;
        tmp = motion->vy;
        tmp += gravity;
        motion->vy = tmp;
        if (tmp > 0x80000)
            motion->vy = 0x80000;
        velocity = motion->y;
        velocity += motion->vy;
        motion->y = velocity;
        off = 0x18A8;
        pageBase = (u8 *)(off + ((u32)gMainWorkspace));
        terrainHit = getTileTerrainB((s32)(gTilemapPages + ((*pageBase) << 6)), *((s32 *)(work + 4)), velocity) << 16;
        timer = work + 0x30;
        if (terrainHit != 0) {
            work = pageBase; /* work is dead here; reused as the page-index pointer */
            pagePtr = work;
            do {
                velocity = motion->y;
                velocity -= 0x10000;
                motion->y = velocity;
                terrain = (u16)getTileTerrainB((s32)(gTilemapPages + ((*pagePtr) << 6)), motion->x, velocity);
            } while (terrain != 0);
            *((s32 *)(motionBytes + 0x48)) = terrain;
            motion->vy = terrain;
        }
    }
    setSpriteScreenPosition(sprite, motion);
    timerStatus = stepDelayTimer(timer, sprite);
    if (timerStatus == 0) {
        void *recA;
        void *recB;
        void *recC;
        void *recD;
        void **handlerTable;
        s32 zero;
        startEffectTimer(timer, 0, (void *)0x08472AD4);
        zero = 0;
        motion->lifeTimer = 0x12C;
        recA = *((void * volatile *)(motionBytes + 0x3C));
        *((s16 *)((u8 *)recA + 0x6)) = 0xA | zero;
        recB = *((void * volatile *)(motionBytes + 0x3C));
        *((s16 *)((u8 *)recB + 0x8)) = 6;
        recC = *((void * volatile *)(motionBytes + 0x3C));
        *((s16 *)((u8 *)recC + 0xA)) = (s16)timerStatus;
        recD = *((void * volatile *)(motionBytes + 0x3C));
        *((u16 *)((u8 *)recD + 0xC)) = spriteFieldC;
        *((u8 *)((entity + (2 * (*((s16 *)(entity + 0x22))))) + 0x19)) = (u8)zero;
        handlerTable = (void **)0x08671BB0;
        invokeScriptStep(entity + 0x18, entity + 0x22, (s32)(*handlerTable));
    }
    tmp = (motion->soundTimer) - 1;
    motion->soundTimer = tmp;
    if (tmp == 0) {
        playSound(0x96);
        motion->soundTimer = 0x0F;
    }
    cullOffscreenEntity(entity, sprite);
}
