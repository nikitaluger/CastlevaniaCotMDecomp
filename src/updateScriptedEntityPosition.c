extern void stepAnimationTrack(void *a, void *b);
extern s32 sub_080C31E0(void *a, void *b);

extern u8 gCameraState[];
extern u8 gMainWorkspace[];

/* Tick a scripted entity's animation track; when the animation ends, dispatch
 * the next script step via the entity's handler. Otherwise recompute the
 * sprite's screen coordinates from the camera scroll tables. */
void updateScriptedEntityPosition(void *entity)
{
    void *sprite;
    void *work;
    void *animTrack;
    u8 *cameraBase;
    u8 *frameCounter;
    u8 *scrollXTable;
    u8 *scrollYTable;
    u32 scrollRow;

    sprite = *(void **)((u8 *)entity + 0x38);
    work = *(void **)((u8 *)entity + 0x3C);
    animTrack = (u8 *)work + 0x34;

    stepAnimationTrack(sprite, animTrack);
    if (*(u8 *)animTrack & 2) {
        sub_080C31E0(entity, *(void **)((u8 *)entity + 0x24));
        return;
    }

    {
        cameraBase = gCameraState;
        frameCounter = gMainWorkspace;
        frameCounter += BEHAVIOR_WORKSPACE_COUNTER;

        scrollRow = ((u32)*frameCounter + 1) * BEHAVIOR_SCROLL_STEP;
        scrollXTable = cameraBase + BEHAVIOR_SCROLL_X_OFFSET;
        *(u32 *)((u8 *)sprite + 0x14) = *(u32 *)((u8 *)work + 0x08) - ((*(u32 *)(scrollXTable + scrollRow) + BEHAVIOR_SCROLL_BIAS_X) & BEHAVIOR_FRAC_MASK);

        scrollRow = ((u32)*frameCounter + 1) * BEHAVIOR_SCROLL_STEP;
        scrollYTable = cameraBase + BEHAVIOR_SCROLL_Y_OFFSET;
        *(u32 *)((u8 *)sprite + 0x18) = *(u32 *)((u8 *)work + 0x0C) - ((*(u32 *)(scrollYTable + scrollRow) + BEHAVIOR_SCROLL_BIAS_Y) & BEHAVIOR_FRAC_MASK);
    }
}
