extern void setPolarOffset(void *, s32, s32);
extern void reverseProjectileDirection(void *);
extern void initProjectilePositionFromParams(void *, void *, void *, void *);
extern void invokeScriptStep(void *, void *, void *);
extern void *gScriptCallbackTable;

/* Update a projectile: turn its angle and speed into velocity, advance its
 * position, flip its orientation every 20 frames and sync its sprite. */
/**
 * Updates a projectile's motion from angle and speed, advances its position, reverses direction every
 * 20 frames, and syncs its sprite position.
 */
void updateProjectileMotionStep(void *actor)
{
    void *sprite;
    u8 *body;
    u8 *projectile;
    s16 scriptIndex;
    s32 scriptOffset;
    u32 angle;

    sprite = *(void **)((u8 *)actor + 0x38);
    body = *(u8 **)((u8 *)actor + 0x3C);
    projectile = body + 0x48;

    angle = ~*(u32 *)(projectile + 0x0C);
    angle += 0xFFFF8001;
    angle &= 0xFFFF;
    setPolarOffset(body, angle, *(s32 *)(projectile + 0x10));

    *(u32 *)(projectile + 0x04) += *(u32 *)(body + 0x10);
    *(u32 *)(projectile + 0x08) += *(u32 *)(body + 0x14);

    scriptIndex = *(s16 *)((u8 *)actor + 0x22);
    scriptOffset = scriptIndex * 2;
    if (((u8 *)scriptOffset + (s32)(u8 *)actor)[0x19] == 0x14) {
        reverseProjectileDirection(projectile);

        scriptIndex = *(s16 *)((u8 *)actor + 0x22);
        scriptOffset = scriptIndex * 2;
        ((u8 *)scriptOffset + (s32)(u8 *)actor)[0x19] = 0;

        {
            void **scriptTable = &gScriptCallbackTable;
            void *scriptCursor = (u8 *)actor + 0x18;
            void *scriptIndexPtr = (u8 *)actor + 0x22;
            invokeScriptStep(scriptCursor, scriptIndexPtr, *scriptTable);
        }
    }

    initProjectilePositionFromParams(actor, sprite, body, projectile);
}
