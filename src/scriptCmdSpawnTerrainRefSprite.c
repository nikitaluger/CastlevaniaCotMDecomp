extern struct CC_KindTable gSpriteKindTable[];
extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void initSpriteGraphics(u8 *, u8 *, void *);
extern void *allocEffectPart(void);
extern void setAnimationFrame(u8 *, u8 *, s32, s32);
extern void registerScriptObject(u8 *, s32);
extern void updateSpawnedRefSprite(void);
extern void sub_080C31E0(void *, u32);
extern s32 computeTerrainSegment(u8 *, u8 *);
extern s32 _call_via_r1(u8 *, s32);
extern s32 invokeScriptStep(u8 *, u8 *, s32);
extern u8 gSpriteAnimDataTable[];
extern u16 D_080CFD78[];
#define gSpriteAffineParams D_080CFD78

struct SpriteDef {
    u8 unused;
    u8 kind;
    u8 subkind;
    u8 state;
    u16 gfxA;
    u16 affine0;
    u16 affine1;
    u16 affine2;
    u16 affine3;
    u16 palette;
    u32 sprite;
    u16 timer;
};
struct SpawnedObject {
    u8 _0[8];
    s32 x;
    s32 y;
    u32 f10;
    u32 f14;
    u32 frameIndex;
    s16 kind;
    u8 _1E[4];
    s16 slot;
    u32 updateFn;
    struct SpriteDef *spriteDef;
    u8 _2C[8];
    u8 anim[0x24];
};
struct ScriptRef { s16 value0; s16 value1; s16 type; u16 flags; };
struct RefHolder { u8 _0[4]; struct ScriptRef *ref; };
struct ScriptThread {
    u8 _0[2];
    u16 flags;
    u8 _4[0x22 - 4];
    s16 stateIndex;
    u8 _24[0x38 - 0x24];
    u8 *sprite;
    struct SpawnedObject *state;
    u8 _40[0x4C - 0x40];
    s16 f4C;
    u8 _4E[6];
    s16 f54;
    u8 _56[0xAC - 0x56];
    struct RefHolder *refHolder;
};
struct MainWorkspace { u8 _0[0x18A8]; u8 mapIndex; u8 _18A9[0x19]; u16 gfxFlag; };
struct CameraState { u8 _0[0x1278]; u32 cameraX; u32 cameraY; };
struct KindTable { u16 tile; s16 frame; u16 mode; u8 _6[0x14 - 6]; };
extern struct MainWorkspace gMainWorkspace;
extern struct CameraState gCameraState;

typedef struct Rec_sub_08058E78_sprite {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x10];
    u32 m14;
    u32 m18;
    u32 m1C;
} Rec_sub_08058E78_sprite;
typedef struct Rec_sub_08058E78_anim14 {
    u8 pad0[0x4];
    u32 m4;
} Rec_sub_08058E78_anim14;
typedef struct Rec_sub_08058E78_timerByte {
    u8 pad0[0x19];
    u8 m19;
} Rec_sub_08058E78_timerByte;
typedef struct { s16 v; } Field_s16;
typedef struct { u16 v; } Field_u16;
typedef struct { u32 v; } Field_u32;
typedef struct { u8 * v; } Field_u8;
void scriptCmdSpawnTerrainRefSprite(struct ScriptThread *thread)
{
    Rec_sub_08058E78_sprite *sprite;
    struct SpawnedObject *work;
    struct SpawnedObject *newWork;
    u8 *anim;
    Rec_sub_08058E78_anim14 *anim14;
    s32 slot;
    u32 attrs;
    u8 *camera;
    u8 *kindTable;
    s32 *callbackSlot;
    struct RefHolder *refHolder;
    s32 refType;

    refHolder = thread->refHolder;
    sprite = allocSpriteObject();
    work = NULL;
    slot = 0;
    if ((sprite == NULL) ||
        (thread->sprite = sprite, allocWorkSlot((u8 *)thread, 0, 0x6C, 0), newWork = thread->state, newWork == NULL) ||
        (work = newWork, anim = (u8 *)work + 0x34, work->updateFn = (((Field_u32 *) ((u8 *)thread + 0x24))->v), (((Field_u32 *) ((u8 *)thread + 0x24))->v) = (u32)updateSpawnedRefSprite,
         refType = refHolder->ref->type,
         ({ u16 spriteKind; switch (refType) { case 0x163: spriteKind = 0x53; break; case 0x164: spriteKind = 0x7B; break; default: goto _skip_kind; } work->kind = spriteKind; _skip_kind: 0; }),
         kindTable = (u8 *)gSpriteKindTable,
         work->frameIndex = ((struct KindTable *)(kindTable + ((s32)work->kind * 0x14)))[0].frame,
         work->x = (s16)refHolder->ref->value0 << 16, work->y = (s16)refHolder->ref->value1 << 16,
         slot = findKindIndex(work->kind), work->slot = slot, ((s32)(slot << 16) < 0)) ||
        (initSpriteGraphics(sprite, anim, gSpriteAnimDataTable + (work->kind * 0xC)), work->spriteDef = (struct SpriteDef *)allocEffectPart(), work->spriteDef == NULL)) {
        sub_080C31E0((u8 *)thread, (((Field_u32 *) ((u8 *)thread + 0x24))->v));
        return;
    }
    work->spriteDef->kind = 0;
    work->spriteDef->subkind = 8;
    work->spriteDef->state = 1;
    work->spriteDef->gfxA = ((struct KindTable *)kindTable)[work->kind].tile;
    work->spriteDef->affine0 = gSpriteAffineParams[0];
    work->spriteDef->affine1 = gSpriteAffineParams[1];
    work->spriteDef->affine2 = gSpriteAffineParams[2];
    work->spriteDef->affine3 = gSpriteAffineParams[3];
    work->spriteDef->palette = ((struct KindTable *)kindTable)[work->kind].mode;
    work->spriteDef->sprite = (u32)sprite;
    work->spriteDef->timer = 0;
    attrs = (*(u16 *)sprite & 0xC00) |
          ((((((Field_s16 *) ((u8 *)work + 0x22))->v) << 6) + 0x200) |
           (((((Field_u16 *) ((u8 *)work + 0x22))->v) + 8) << 12));
    *(u16 *)sprite = attrs;
    *(u16 *)sprite = attrs | gMainWorkspace.gfxFlag;
    sprite->m1C = 0x8000000A;
    camera = (u8 *)&gCameraState;
    { u32 scrollOffset = 0x1278; sprite->m14 = work->x - ((*(u32 *)(camera + scrollOffset + ((gMainWorkspace.mapIndex + 1) << 6)) + 0x8000) & 0xFFFF0000); }
    { u32 scrollOffset = 0x127C; sprite->m18 = work->y - ((*(u32 *)(camera + scrollOffset + ((gMainWorkspace.mapIndex + 1) << 6)) + 0xFFFF8000) & 0xFFFF0000); }
    anim14 = anim + 0x14;
    if (computeTerrainSegment((u8 *)work, anim + 0x18) == 0) {
        sub_080C31E0((u8 *)thread, (((Field_u32 *) ((u8 *)thread + 0x24))->v));
        return;
    }
    anim14->m4 = 0;
    if (refHolder->ref->flags & 1) {
        sprite->m2 |= 0x10;
        *(u32 *)anim14 = 0x4000;
    } else {
        *(u32 *)anim14 = 0xFFFFC000;
    }
    (((Field_u16 *) ((u8 *)work + 4))->v) |= 0x100;
    setAnimationFrame(sprite, anim, 0, 1);
    registerScriptObject((u8 *)thread, 0);
    thread->flags |= 0x1000;
    *(u8 *)((u8 *)thread + 2 * thread->stateIndex + 0x19) = 0;
    callbackSlot = (s32 *)0x08671BB0;
    invokeScriptStep((u8 *)thread + 0x18, (u8 *)thread + 0x22, *callbackSlot);
    {
        u32 timerAddr = 2 * (u32)thread->stateIndex;
        Rec_sub_08058E78_timerByte *timerByte;
        timerAddr += (u32)thread;
        timerByte = (u8 *)timerAddr;
        timerByte->m19 = timerByte->m19 + 1;
    }
    {
        u8 *stepByte = (u8 *)thread + 0x18;
        stepByte += thread->stateIndex * 2;
        _call_via_r1((u8 *)thread, *(s32 *)((((Field_u8 *) ((u8 *)thread + 0x14))->v) + *stepByte * 4));
    }
}
