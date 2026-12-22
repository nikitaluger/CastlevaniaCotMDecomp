extern void stepAnimationTrack(s32, void *);
extern void moveEntityWithCollision(void *, s32);
extern s32 objectWithinFocusRadius(void *, s32);
extern void setSpriteFlipForDirection(s32, s32);
extern s32 applyFacingSign(s32, s32);
extern void setSpriteFacingToTarget(s32, s32);
extern void startEnemyAction(u8, s32, void *, s32);
extern void invokeScriptStep(void *, void *, s32);
extern u32 gScriptCallbackTable;

/* Update a falling enemy: integrate gravity, face the player, and when the
 * player is close enough, lunge toward them and play animation 1. */
/**
 * Updates a falling enemy by applying gravity/collision and facing the player, then lunging toward the
 * player and triggering action 1 when within range.
 */
void updateFallingEnemyLunge(void *self) {
    u8 *selfActor = (u8 *)self;
    s32 sprite = *(s32 *)(selfActor + 0x38);
    u8 *body = *(u8 **)(selfActor + 0x3C);
    u8 *animState = body + 0x34;
    s32 lungeSpeed;
    moveEntityWithCollision(body, 0x16C1);                  /* gravity + tile collision */
    stepAnimationTrack(sprite, animState);                  /* refresh animation frame */
    setSpriteFacingToTarget(sprite, *(s32 *)(body + 0x08));   /* face the player */
    if (objectWithinFocusRadius(body, 0x600000) != 0) {     /* player within range */
        lungeSpeed = applyFacingSign(sprite, 0xFFFD0000);       /* lunge speed, toward player */
        *(s32 *)(body + 0x10) = lungeSpeed;
        setSpriteFlipForDirection(sprite, lungeSpeed);
        startEnemyAction(1, sprite, body, (s32)animState);
        *(u8 *)(selfActor + (*(s16 *)(selfActor + 0x22) * 2) + 0x19) = 0;
        {
            s32 *scriptBase = (s32 *)&gScriptCallbackTable;
            invokeScriptStep(selfActor + 0x18, selfActor + 0x22, *scriptBase);
        }
    }
}
