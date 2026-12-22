/* Timed scripted actor spawner (sub_080537AC): allocate a sprite object and a
 * 0x54-byte work block, install the per-frame update handler sub_08053DCC,
 * derive the work parameters from the kind table, allocate the render part,
 * position it against the camera scroll, then resume the script step. */
extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, s32);
extern void *allocEffectPart(void);
extern void setAnimationFrame(u8 *, u8 *, s32, s32);
extern void registerScriptObject(u8 *, s32);
extern void sub_08053DCC(void *);
extern s32 sub_08013C2C(s32);
extern void setTimedActorHitbox(void);
extern void _call_via_r1(void *, s32);
extern void invokeScriptStep(void *, void *, s32);

extern u8 gSpriteKindTable[];
extern u8 gSpriteAnimDataTable[];
extern u16 gTimedHitboxDefault[];
extern struct FixedEffectWorkspace gMainWorkspace;
extern struct FixedEffectScroll gCameraState;
extern s32 gScriptCallbackTable[];

struct TimedActor {
    u8 _0[2];
    u16 flags;        /* 0x02 */
    u8 _4[0x22 - 4];
    s16 stateIndex;   /* 0x22 */
    u8 _24[0x38 - 0x24];
    u8 *sprite;       /* 0x38 */
    struct TimedActorWork *work; /* 0x3C */
    u8 _40[0xAC - 0x40];
    void *payload;    /* 0xAC */
};

struct TimedActorWork {
    u8 _0[8];
    s32 x;            /* 0x08: world X, 16.16, from the payload reference */
    s32 y;            /* 0x0C: world Y, 16.16 */
    s32 param;        /* 0x18: parameter word from the kind table */
    s16 kind;         /* 0x1C: sprite kind (0x50 / 0x88 / 0x89) */
    u8 _1E[4];
    s16 slot;         /* 0x22: index returned by findKindIndex */
    u8 _24[8];
    u32 updateFn;     /* 0x24: previous update handler */
    void *part;       /* 0x28: render part allocated by allocEffectPart */
};

void sub_080537AC(struct TimedActor *thread)
{
    u8 *sprite;
    struct TimedActorWork *work;
    u8 *anim;
    u8 *kindTable;
    u32 oamAttrs;
    u8 *scrollRows;
    s32 *callbackTable;
    s32 kind;
    s32 mapped;
    void *payload;
    u8 *temp;
    int temp2;

    payload = thread->payload;
    sprite = allocSpriteObject();
    if ((sprite == NULL) ||
        (thread->sprite = sprite,
         allocWorkSlot((u8 *)thread, 0, 0x54, 0),
         work = thread->work, work == NULL) ||
        (anim = (u8 *)work + 0x34,
         work->updateFn = *(u32 *)((u8 *)thread + 0x24),
         *(u32 *)((u8 *)thread + 0x24) = (u32)sub_08053DCC,
         kind = *(s16 *)(*(void **)(payload + 4) + 4),
         mapped = (kind == 0x14D) ? 0x88 : ((kind == 0x14E) ? 0x89 : ((kind == 0x14C) ? 0x50 : work->kind)),
         work->kind = mapped,
         kindTable = (u8 *)gSpriteKindTable,
         work->param = *(s32 *)(kindTable + work->kind * 0x14 + 2),
         work->x = *(s16 *)(*(void **)(payload + 4)) << 16,
         work->y = *(s16 *)(*(void **)((thread->payload) + 4) + 2) << 16,
         kind = findKindIndex(work->kind),
         work->slot = kind, ((s32)(kind << 16) < 0)) ||
        (initSpriteGraphics(sprite, anim, (s32)gSpriteAnimDataTable + work->kind * 0xC),
         work->part = allocEffectPart(), work->part == NULL)) {
        _call_via_r1((u8 *)thread, *(s32 *)((u8 *)thread + 0x24));
        return;
    }
    *(u8 *)((u8 *)work->part + 1) = 0;
    *(u8 *)((u8 *)work->part + 2) = 8;
    *(u8 *)((u8 *)work->part + 3) = 1;
    *(u16 *)((u8 *)work->part + 4) = *(u16 *)(kindTable + work->kind * 0x14);
    *(u16 *)((u8 *)work->part + 6) = gTimedHitboxDefault[0];
    *(u16 *)((u8 *)work->part + 8) = gTimedHitboxDefault[1];
    *(u16 *)((u8 *)work->part + 10) = gTimedHitboxDefault[2];
    *(u16 *)((u8 *)work->part + 12) = gTimedHitboxDefault[3];
    *(u16 *)((u8 *)work->part + 14) = *(u16 *)(kindTable + work->kind * 0x14 + 4);
    *(u32 *)((u8 *)work->part + 16) = (u32)sprite;
    *(u16 *)((u8 *)work->part + 20) = (u16)0;
    oamAttrs = (*(u16 *)sprite & 0xC00) |
          (((*(s16 *)((u8 *)work + 0x22) << 6) + 0x200) |
           ((*(u16 *)((u8 *)work + 0x22) + 8) << 12));
    *(u16 *)sprite = oamAttrs;
    *(u16 *)sprite = oamAttrs | gMainWorkspace.gfxFlags;
    *(u32 *)(sprite + 0x1C) = 0x8000000E;
    *(u32 *)(sprite + 0x14) = work->x - ((*(u32 *)((scrollRows = (u8 *)&gCameraState) + 0x1278 + ((gMainWorkspace.frameCounter + 1) << 6)) + 0x8000) & 0xFFFF0000);
    temp2 = (gMainWorkspace.frameCounter + 1) << 6;
    temp = scrollRows + 0x127C;
    *(u32 *)(sprite + 0x18) = work->y - ((*(u32 *)(temp + temp2) + 0xFFFF8000) & 0xFFFF0000);
    *(u32 *)(anim + 0x14) = (u32)0;
    setAnimationFrame(sprite, anim, 0, 1);
    setTimedActorHitbox();
    registerScriptObject((u8 *)thread, 0);
    callbackTable = gScriptCallbackTable;
    thread->flags |= 0x1000;
    *(u8 *)((u8 *)thread + 2 * thread->stateIndex + 0x19) = 0;
    invokeScriptStep((u8 *)thread + 0x18, (u8 *)thread + 0x22, *callbackTable);
    *(u8 *)((u8 *)thread + 2 * thread->stateIndex + 0x19) += 1;
}
