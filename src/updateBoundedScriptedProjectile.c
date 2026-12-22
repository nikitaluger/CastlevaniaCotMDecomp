s32 hitTestEntities(void *);
void sub_08005E80(s32);
s32 sub_08013B5C(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);
void invokeScriptStep(void *, void *, s32);

struct F0 { u16 f0; };

/** Updates a bounded scripted projectile: despawns out of range, handles hit
 * trigger by advancing script, otherwise advances to the next script action
 * when its update check completes, then syncs sprite position. */
void updateBoundedScriptedProjectile(u8 *self) {
    u8 *parent = *(u8 **)(self + 0x38);
    u8 *obj = *(u8 **)(self + 0x3C);

    if ((u32)(*(u32 *)(obj + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(obj + 0xC) <= -0x200000 ||
        *(s32 *)(obj + 0xC) > 0x021FFFFF) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    if (hitTestEntities(*(void **)(obj + 0x28)) != 0) {
        ((struct F0 *)obj)->f0 |= 1;
    }

    if (*(u16 *)obj & 1) {
        s32 slotOff;
        u8 *slots;
        s32 *argTable;
        u8 slotByte;
        sub_08005E80(0x189);
        *(u8 *)(*(u8 **)(obj + 0x28) + 1) = 0;
        slotOff = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)slotOff + (u32)self + 0x19) = 0;
        argTable = (s32 *)0x08671BB0;
        slots = self;
        slots += 0x18;
        invokeScriptStep(slots, self + 0x22, *argTable);
        slotOff = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)slotOff + (u32)self + 0x19) = *(u8 *)((u32)slotOff + (u32)self + 0x19) + 1;
        slotOff = *(s16 *)(self + 0x22) * 2;
        slots += slotOff;
        slotByte = *(u8 *)slots;
        sub_080C31E0(self, *(void **)(slotByte * 4 + *(u32 *)(self + 0x14)));
        return;
    }

    if (sub_08013B5C(parent, obj) == 0) {
        s32 slotOff;
        u8 *slots;
        u8 slotByte;
        *(u32 *)(self + 0x14) = 0x0867071C;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        slotOff = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)slotOff + (u32)self + 0x19) = *(u8 *)((u32)slotOff + (u32)self + 0x19) + 1;
        slotOff = *(s16 *)(self + 0x22) * 2;
        slots = self;
        slots += 0x18;
        slots += slotOff;
        slotByte = *(u8 *)slots;
        sub_080C31E0(self, *(void **)(slotByte * 4 + *(u32 *)(self + 0x14)));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, parent);
}
