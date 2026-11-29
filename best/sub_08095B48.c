extern void sub_08007E24(u16);
extern void playSound(u16);
extern void sub_080C31E0(void *, s32);
extern void sub_080C31E4(void *, void *, s32);
struct GameState { u8 _0[0x3CE]; u8 flag; };
extern struct GameState gGameStatus;
extern u8 D_08100A7E[];
extern u8 gMainObjTimerCallbacks[];

struct VS { u16 flags; u16 pad; u8 *sub; };

void sub_08095B48(u8 *entity) {
    struct GameState *status = &gGameStatus;
    struct VS *variantSrc = *(struct VS **)(entity + 0xAC);
    u16 variant;
    u16 sound;
    u16 effect;
    s16 slot;
    u8 command;
    u8 *r4b;
    u32 **cbSlot;

    variantSrc->flags |= 4;
    do { do { sub_08007E24(*(u16 *)(variantSrc->sub + 8)); } while (0); } while (0);
    variant = *(u16 *)(variantSrc->sub + 6) & 0xF;
    switch (variant) {
    case 0: sound = 0x3C7; break;
    case 1: sound = 0x3C8; break;
    case 2: sound = 0x3C9; break;
    case 3: sound = 0x3CA; break;
    case 4: sound = 0x3CB; break;
    case 5: sound = 0x1B4; break;
    case 6: sound = 0x3CC; break;
    case 7: sound = 0x3CD; break;
    case 8: status->flag = 1; sound = 0x1B4; break;
    default: sound = 0x1B4; break;
    }
    do { playSound(sound); } while (0);
    {
        u8 *table = D_08100A7E;
        effect = *(u16 *)(table + ((*(u16 *)(variantSrc->sub + 6) & 0xF) << 3));
    }
    if (effect == 0xFFFF) {
        sub_080C31E0(entity, *(s32 *)(entity + 0x24));
    } else {
        slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + slot * 2 + 0x19) = 0;
        cbSlot = (u32 **)&gMainObjTimerCallbacks;
        r4b = (u8 *)((char *)entity + 0x18);
        sub_080C31E4(r4b, (char *)entity + 0x22, (s32)*cbSlot);
        slot = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + slot * 2 + 0x19) += 1;
        slot = *(s16 *)(entity + 0x22);
        command = *(u8 *)(r4b + slot * 2);
        ((void (**)(void *))*(u32 *)(entity + 0x14))[command](entity);
    }
}
