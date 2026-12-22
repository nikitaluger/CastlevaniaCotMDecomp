struct FlagsAt0 { u16 flags; };
void sub_080C31E0(void *, void *);
void sub_080C31E8(void *, void *, s32, void *);
s32 updateObjectDisplayState(void *, void *);
void *hitTestEntities(void *);
void playSound(s32);
void *spawnEffectAt(s32, s32, u16);
void syncSpriteToWorldPosition(void *, void *);
extern void *gScriptEventCallbackTable;

/** Updates a scripted actor with world-bounds culling: handles hit/contact flags,
 * optional script callback dispatch, effect spawn on completion, script-state
 * advancement, and sprite position sync. */
void updateBoundedScriptedActor(u8 *self) {
    void *sprite = *(void **)(self + 0x38);
    u8 *state = *(u8 **)(self + 0x3C);
    s32 x = *(s32 *)(state + 8);
    s32 y;

    if ((u32)(x + 0x001FFFFF) > 0x023FFFFE) goto cleanup;
    y = *(s32 *)(state + 0xC);
    if (y <= (s32)0xFFE00000) goto cleanup;
    if (y > 0x021FFFFF) goto cleanup;
    goto body;
cleanup:
    sub_080C31E0(self, *(void **)(self + 0x24));
    return;
body:

    if (hitTestEntities(*(void **)(state + 0x28)) != 0) {
        ((struct FlagsAt0 *)state)->flags |= 1;
    }

    if (*(u16 *)(*(u8 **)(state + 0x28) + 0x14) & 1) {
        u16 flags = *(u16 *)state & 0xFFFE;
        *(u16 *)state = flags;
        *(u16 *)(*(u8 **)(state + 0x28) + 0x14) &= 0xFFFE;
        {
            s16 step = *(s16 *)(self + 0x22);
            u8 *slot = (u8 *)((u32)step * 2 + (u32)self);
            if (*(u8 *)(slot + 0x1A) <= 3) {
                void **cb;
                *(u8 *)(slot + 0x1B) = 0;
                cb = &gScriptEventCallbackTable;
                sub_080C31E8(self + 0x18, self + 0x22, 4, *cb);
            }
        }
    }

    if (*(u16 *)state & 1) {
        playSound(0x189);
        spawnEffectAt(*(s32 *)(state + 8), *(s32 *)(state + 0xC), 8);
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    if (updateObjectDisplayState(sprite, state) == 0) {
        *(u32 *)(self + 0x14) = (u32)0x0867041C;
        *(u16 *)(self + 0x22) = (u16)(*(u16 *)(self + 0x22) + 1);
        {
            u8 *slot = (u8 *)((u32)(*(s16 *)(self + 0x22)) * 2 + (u32)self);
            slot[0x19] = (u8)(slot[0x19] + 1);
        }
        {
            s32 slotIndex = (*(s16 *)(self + 0x22)) * 2;
            u8 *slotBase = self + 0x18;
            u8 slotByte = *(slotBase + slotIndex);
            void **dispatchTable = *(void **)(self + 0x14);
            void *dispatchFn = dispatchTable[slotByte];
            sub_080C31E0(self, dispatchFn);
        }
        *(u16 *)(self + 0x22) = (u16)(*(u16 *)(self + 0x22) - 1);
    }

    {
        s32 adjust = *(s32 *)(self + 0x7C);
        *(u16 *)((u8 *)sprite + 8) = (u16)((s32)0xFFFF8000 - adjust);
    }
    syncSpriteToWorldPosition(self, sprite);
}
