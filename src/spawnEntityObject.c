struct Entity {
    u8 _0[2]; u16 flags; u8 _04[0x14 - 0x04]; void *callback;
    u8 _18[0x22 - 0x18]; u16 state16; void *altCallback;
    u8 _28[0x38 - 0x28]; void *object; s32 objectId;
    u8 _40[0x6C - 0x40]; u16 modeFlags;
    u8 _6E[0x7C - 0x6E]; u8 tableIndex;
};
struct SpriteObject {
    u16 flags; u16 flags2; u8 _04[0x1C - 0x04]; u32 state;
};
struct StartFrames {
    u32 w[2];
};
extern struct StartFrames gSpawnStartFrames;
extern u8 gSpriteDefTable[];
struct MainWorkspace {
    u8 _0[0x18C2]; u16 gfxFlags;
};
extern struct MainWorkspace gMainWorkspace;
extern struct SpriteObject *allocSpriteObject(void);
extern void allocWorkSlot(void *, s32, s32, s32);
extern void initSpriteGraphics(void *, s32, u8 *);
extern void setAnimationFrame(void *, s32, s16, s32);
extern void sub_080C31E0(void *, void *);
extern void updateEntityObject(void);

/* Allocate and configure an object for this entity, then hand control to the
 * entity's update callback. */
void spawnEntityObject(struct Entity *entity) {
    struct StartFrames startFrames = gSpawnStartFrames;
    struct SpriteObject *sprite = allocSpriteObject();
    s32 spriteId;
    void *cb;

    if (sprite == NULL) { sub_080C31E0(entity, entity->altCallback); return; }
    entity->object = sprite;
    allocWorkSlot(entity, 0, 0x14, 0);
    spriteId = entity->objectId;
    if (spriteId == 0) { sub_080C31E0(entity, entity->altCallback); return; }

    initSpriteGraphics(sprite, spriteId, gSpriteDefTable);
    setAnimationFrame(sprite, spriteId, ((s16 *)startFrames.w)[entity->tableIndex * 2], 0);

    switch (entity->modeFlags & 0x30) {
    case 0x10: sprite->flags2 = 0x10 | sprite->flags2; break;
    case 0x20: sprite->flags2 = 0x20 | sprite->flags2; break;
    case 0x30: sprite->flags2 = sprite->flags2 | 0x30; break;
    }

    sprite->state = (entity->modeFlags & 0xF) | 0x80000000;
    sprite->flags = sprite->flags | gMainWorkspace.gfxFlags;
    sprite->flags2 = sprite->flags2 | 0x400;
    entity->flags = 0x800 | entity->flags;
    cb = updateEntityObject;
    entity->callback = cb;
    entity->state16 = 1;
    sub_080C31E0(entity, cb);
}
