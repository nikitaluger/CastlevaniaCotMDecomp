extern void scanSaveSlotFlags(void *, void *);
extern void playSoundAndLoadTiles(u16, u16, s32);
extern void sub_0800B9A8(s32, s32, void *);
extern void sub_0800BDBC(void *, void *, u32);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E4(void *, void *, s32);
extern u16 gCameraState[];
extern u16 gMenuSoundTable[];

void updateSaveMenuActor(void *arg0) {
    u8 *self = (u8 *)arg0;
    u8 *source = *(u8 **)(self + 0x3C);
    u8 *entry;
    u8 value;
    s32 *lit;

    scanSaveSlotFlags(self, source);
    *(u8 *)(self + 0x54) = 0xFF;
    value = *(u8 *)(source + 0x635);
    switch (value) {
    case 0: {
        u16 *tbl = gMenuSoundTable;
        u32 off = 0x636;
        playSoundAndLoadTiles(tbl[*(u8 *)(source + off)], 0x9C << 2, off - 0x36);
        *(u8 *)(self + 0x50) = 0;
        break;
    }
    case 1:
        playSoundAndLoadTiles(0x81D4, 0x9C << 2, 0x600);
        sub_0800B9A8(*(s8 *)(self + 0x50), 0, source);
        break;
    case 3: {
        u32 off = 0x638;
        if (*(u8 *)(source + off) != 0)
            playSoundAndLoadTiles(0x81D5, 0x9C << 2, off - 0x38);
        else
            playSoundAndLoadTiles(0x81DD, 0x9C << 2, off - 0x38);
        sub_0800B9A8(*(s8 *)(self + 0x50), 0, source);
        break;
    }
    case 2:
    case 4:
        sub_0800BDBC(source + 0x600, source, 0x06004A20 + ((gCameraState[0x951] & 0xC) << 12));
        break;
    case 5:
        if (*(u8 *)(source + 0x638) != 0)
            playSoundAndLoadTiles(0x81D6, 0x9C << 2, 0x600);
        else
            playSoundAndLoadTiles(0x81DD, 0x9C << 2, 0x600);
        sub_0800B9A8(*(s8 *)(self + 0x50), 1, source);
        sub_0800B9A8(*(s8 *)(self + 0x54), 2, source);
        break;
    case 6:
        if (*(u8 *)(source + 0x638) != 0)
            playSoundAndLoadTiles(0x81DA, 0x9C << 2, 0x600);
        else
            playSoundAndLoadTiles(0x81DD, 0x9C << 2, 0x600);
        sub_0800B9A8(*(s8 *)(self + 0x50), 0, source);
        break;
    }
    *(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19) = 0;
    lit = (s32 *)0x08671BB0;
    entry = self + 0x18;
    sub_080C31E4(entry, self + 0x22, *lit);
    (*(u8 *)(self + *(s16 *)(self + 0x22) * 2 + 0x19))++;
    entry += *(s16 *)(self + 0x22) * 2;
    sub_080C31E0(self, *(s32 *)((u8 *)*(void **)(self + 0x14) + *entry * 4));
}
