extern s32 updateObjectDisplayState(void *sprite, void *state);
extern void stepAnimationTrack(void *sprite, void *animState);
extern s32 sub_080C31E0(void *actor, void *handler);

extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/**
 * Applies the actor’s display state; if not fully handled, steps its animation
 * and, if animation flag bit1 is set, switches to the actor’s off-screen/state
 * handler. Then updates the sprite’s screen position from the current camera.
 */
void updateActorWithDisplayState(void *actor)
{
    void *sprite;
    void *actorData;
    u8 *animTrack;

    sprite = *(void **)((u8 *)actor + 0x38);
    actorData = *(void **)((u8 *)actor + 0x3C);
    animTrack = (u8 *)actorData + 0x34;

    if (updateObjectDisplayState(sprite, actorData) == 0) {
        stepAnimationTrack(sprite, animTrack);
        if (*animTrack & 2) {
            sub_080C31E0(actor, *(void **)((u8 *)actor + 0x24));
            return;
        }
    }

    {
        u8 *cameraTable = gCameraState;
        u8 *cameraIndexPtr = gMainWorkspace;
        u8 *camXBase;
        u8 *camYBase;
        u32 cameraOffset;

        cameraIndexPtr += 0x18A8;

        cameraOffset = ((u32)*cameraIndexPtr + 1) * 0x40;
        camXBase = cameraTable + 0x1278;
        *(u32 *)((u8 *)sprite + 0x14) = *(u32 *)((u8 *)actorData + 0x08) - ((*(u32 *)(camXBase + cameraOffset) + 0x8000) & 0xFFFF0000);

        cameraOffset = ((u32)*cameraIndexPtr + 1) * 0x40;
        camYBase = cameraTable + 0x127C;
        *(u32 *)((u8 *)sprite + 0x18) = *(u32 *)((u8 *)actorData + 0x0C) - ((*(u32 *)(camYBase + cameraOffset) + 0xFFFF8000) & 0xFFFF0000);
    }
}
