/* Update an entity's view flags and accumulate the body's x/y deltas; when the
 * animation frame reaches its end marker, reset the accumulators and frame and
 * run the next animation command. */
extern void refreshMotionTrail(void *, void *);
extern void invokeScriptStep(void *, void *, s32);
extern s32 gScriptCallbackTable;

/**
 * Updates the entity's view flags and motion accumulators each frame. When the animation step byte
 * reaches the end marker (0xC), resets accumulators and frame state and advances to the next script
 * step, then refreshes the motion trail.
 */
void updateEntityFrame(void *self) {
    u16 *viewFlags = *(u16 **)((u8 *)self + 0x38);
    void *state = *(void **)((u8 *)self + 0x3C);
    u8 *motion = (u8 *)state + 0x48;
    s16 *self16 = (s16 *)self;
    if (!(*(u8 *)((u8 *)self + self16[0x11] * 2 + 0x19) & 2)) {
        *viewFlags = (*viewFlags & 0xFFF) | 0xE000;
    }
    {
        u8 *accum = (u8 *)state + 0xFC;
        *(s32 *)accum += *(s32 *)((u8 *)state + 0x14C);
        *(s32 *)((u8 *)state + 0x100) += *(s32 *)((u8 *)state + 0x150);
        if (*(u8 *)((u8 *)self + self16[0x11] * 2 + 0x19) == 0xC) {
            *(s32 *)((u8 *)state + 0x100) = 0;
            *(s32 *)accum = 0;
            *(u8 *)((u8 *)self + self16[0x11] * 2 + 0x19) = 0;
            {
                s32 *callbacks = &gScriptCallbackTable;
                invokeScriptStep((u8 *)self + 0x18, (u8 *)self + 0x22, *callbacks);
            }
        }
    }
    refreshMotionTrail(self, motion);
}
