s32 updateObjectDisplayState(void *, void *);
void syncSpriteToWorldPosition(void *, void *);
void sub_080C31E0(void *, void *);

void sub_080B6FCC(void *arg0) {
    u8 *sprite = *(u8 **)((u8 *)arg0 + 0x38);
    u8 *work = *(u8 **)((u8 *)arg0 + 0x3C);
    s32 scriptOff;
    u8 *cmdArray;
    u8 cmdByte;

    if ((u32)(*(s32 *)(work + 8) + 0x001FFFFF) > 0x023FFFFEu ||
        *(s32 *)(work + 0xc) <= (s32)0xFFE00000 ||
        *(s32 *)(work + 0xc) > 0x021FFFFF) {
        sub_080C31E0(arg0, *(void **)((u8 *)arg0 + 0x24));
        return;
    }
    if (updateObjectDisplayState(sprite, work) == 0) {
        *(u32 *)((u8 *)arg0 + 0x14) = 0x086704A4;
        *(u16 *)((u8 *)arg0 + 0x22) = *(u16 *)((u8 *)arg0 + 0x22) + 1;
        scriptOff = *(s16 *)((u8 *)arg0 + 0x22) * 2;
        *(u8 *)((u32)scriptOff + (u32)arg0 + 0x19) = *(u8 *)((u32)scriptOff + (u32)arg0 + 0x19) + 1;
        scriptOff = *(s16 *)((u8 *)arg0 + 0x22) * 2;
        cmdArray = arg0;
        cmdArray += 0x18;
        cmdArray += scriptOff;
        cmdByte = *(u8 *)cmdArray;
        sub_080C31E0(arg0, *(void **)(cmdByte * 4 + *(u32 *)((u8 *)arg0 + 0x14)));
        *(u16 *)((u8 *)arg0 + 0x22) = *(u16 *)((u8 *)arg0 + 0x22) - 1;
    }
    syncSpriteToWorldPosition(arg0, sprite);
}
