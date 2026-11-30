s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);
void sub_080C31E4(void *, void *, s32);

/* Update a bounded target-tracking scripted object: validate its world coordinates, advance the script step (including the mover-takeover branch), refresh the object's display state and sync the sprite to the target. */ void updateBoundedTargetTracker(u8 *self)
{
    u8 *target = *(u8 **)(self + 0x38);
    u8 *owner = *(u8 **)(self + 0x3C);

    if ((u32)(*(u32 *)(owner + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(owner + 0xC) <= -0x200000 ||
        *(s32 *)(owner + 0xC) > 0x021FFFFF) {
        sub_080C31E0(self, *(void **)(self + 0x24));
        return;
    }

    {
        u8 *mover = *(u8 **)(owner + 0x28);
        if (*(u16 *)(mover + 0x14) & 1) {
            { u16 __repair_narrow = 1 | *(u16 *)owner; *(u16 *)owner = __repair_narrow; }
        }

        if (*(u16 *)owner & 1) {
            s32 scriptOff;
            u8 *cmdArray;
            s32 *effectTable;
            u8 cmdByte;
            *(u8 *)(mover + 1) = 0;
            scriptOff = *(s16 *)(self + 0x22) * 2;
            *(u8 *)((u32)scriptOff + (u32)self + 0x19) = 0;
            effectTable = (s32 *)0x08671BB0;
            cmdArray = self + 0x18;
            sub_080C31E4(cmdArray, self + 0x22, *effectTable);
            scriptOff = *(s16 *)(self + 0x22) * 2;
            *(u8 *)((u32)scriptOff + (u32)self + 0x19) = *(u8 *)((u32)scriptOff + (u32)self + 0x19) + 1;
            scriptOff = *(s16 *)(self + 0x22) * 2;
            cmdArray += scriptOff;
            cmdByte = *cmdArray;
            sub_080C31E0(self, *(void **)(cmdByte * 4 + *(u32 *)(self + 0x14)));
            return;
        }
    }

    if (updateObjectDisplayState(target, owner) == 0) {
        s32 scriptOff;
        u8 *cmdArray;
        u8 cmdByte;
        *(u32 *)(self + 0x14) = (u32)0x0866FF3C;
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) + 1;
        scriptOff = *(s16 *)(self + 0x22) * 2;
        *(u8 *)((u32)scriptOff + (u32)self + 0x19) = *(u8 *)((u32)scriptOff + (u32)self + 0x19) + 1;
        scriptOff = *(s16 *)(self + 0x22) * 2;
        cmdArray = self + 0x18;
        cmdArray += scriptOff;
        cmdByte = *cmdArray;
        sub_080C31E0(self, *(void **)(cmdByte * 4 + *(u32 *)(self + 0x14)));
        *(u16 *)(self + 0x22) = *(u16 *)(self + 0x22) - 1;
    }
    syncSpriteToWorldPosition(self, target);
}
