s32 checkActorViewBounds(void *, void *);
void _call_via_r1(void *, void *);
void _call_via_r3(void *, void *, s32, void *);
void *hitTestEntities(void *);
s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void playSound(s32);
extern void *gScriptEventCallbackTable;
extern u8 gMainWorkspace[];
extern u8 gPlayerWorldXOffset[];
extern void *gScriptedEnemyStepHandlers[];

/* Per-frame update for a scripted contact enemy: bail out through its pending
 * callback when off-camera, flag itself on a hit, face the sprite away from the
 * player and play its spawn cue on the first step, then dispatch the current
 * script slot from gScriptedEnemyStepHandlers and sync to the camera. */
void updateScriptedContactEnemy(u8 *entity) {
    void *sprite = *(void **)(entity + 0x38);
    u8 *state = *(u8 **)(entity + 0x3C);
    if (checkActorViewBounds(sprite, state) == 1) {
        _call_via_r1(entity, *(void **)(entity + 0x24));
        return;
    }
    if (hitTestEntities(*(void * volatile *)(state + 0x28)) != 0) {
        u16 flags = *(u16 *)state | 1;
        *(u16 *)state = flags;
    }
    if (*(u16 *)((u8 *)*(u8 * volatile *)(state + 0x28) + 0x14) & 1) {
        u16 flags = *(u16 *)state | 1;
        *(u16 *)state = flags;
    }
    if (*(u16 *)state & 1) {
        u8 *slot = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
        if (*(u8 *)(slot + 0x1A) != 1) {
            if (*(s32 *)((u32)gPlayerWorldXOffset + (u32)gMainWorkspace) < *(s32 *)((u8 *)state + 8)) {
                u16 flags = *(u16 *)((u8 *)sprite + 2) & 0xFFEF;
                *(u16 *)((u8 *)sprite + 2) = flags;
            } else {
                u16 flags = *(u16 *)((u8 *)sprite + 2) | 0x10;
                *(u16 *)((u8 *)sprite + 2) = flags;
            }
            *(u8 *)(*(u8 * volatile *)(state + 0x28) + 1) = 0;
            playSound(0x189);
            {
                u8 *slot2 = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
                slot2[0x1B] = 0;
            }
            { void **callbackSlot = &gScriptEventCallbackTable;
              _call_via_r3(entity + 0x18, entity + 0x22, 1, *callbackSlot); }
        }
    }
    if (updateObjectDisplayState(sprite, state) == 0) {
        *(u32 *)(entity + 0x14) = (u32)gScriptedEnemyStepHandlers;
        *(u16 *)(entity + 0x22) = (u16)(*(u16 *)(entity + 0x22) + 1);
        {
            u8 *slot = (u8 *)((u32)(*(s16 *)(entity + 0x22)) * 2 + (u32)entity);
            slot[0x19] = (u8)(slot[0x19] + 1);
        }
        {
            s32 slotIndex = (*(s16 *)(entity + 0x22)) * 2;
            u8 *slotBase = entity + 0x18;
            u8 slotByte = *(slotBase + slotIndex);
            void **dispatchTable = *(void **)(entity + 0x14);
            void *dispatchFn = dispatchTable[slotByte];
            _call_via_r1(entity, dispatchFn);
        }
        *(u16 *)(entity + 0x22) = (u16)(*(u16 *)(entity + 0x22) - 1);
    }
    syncSpriteToWorldPosition(entity, sprite);
}
