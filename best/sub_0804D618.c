extern u8 gMainWorkspace[];
struct MainWorkspace1870 { u8 _0[0x1870]; u32 slot; };
extern u8 gMainObjTimerCallbacks[];
extern void *spawnBudgetedEffect(void *, s32);
extern s32 getSpriteFacingSign(u8 *);
extern void sub_080C31E4(void *, void *, s32);

typedef struct { unsigned char pad_0[76]; unsigned short field_4C; unsigned char pad_4E[6]; unsigned short field_54; unsigned char pad_56[6]; int field_5C; unsigned char pad_60[12]; unsigned int field_6C; } __repair_record_effect;
void sub_0804D618(void *obj)
{
    u8 *sprite;
    u8 *work;
    u8 *anim;
    u8 *state;
    void *effect;
    s32 x;
    s32 y;

    sprite = *(u8 **)((u8 *)obj + 0x38);
    work = *(u8 **)((u8 *)obj + 0x3C);
    anim = work + 0x34;
    state = work + 0x48;

    if (!(anim[0] & 2)) {
        return;
    }

    effect = spawnBudgetedEffect((void *)((struct MainWorkspace1870 *)gMainWorkspace)->slot, 0x13B);
    if (effect != 0) {
        if (getSpriteFacingSign(sprite) > 0) {
            x = (*(s32 *)(work + 0x08) + (*(s32 *)(work + 0x08) < 0 ? 0xFFFF : 0)) >> 16;
            x += 0x0C;
            ((__repair_record_effect*)effect)->field_4C = x;
            ((__repair_record_effect*)effect)->field_5C = 0x18000;
        } else {
            x = *(s32 *)(work + 0x08);
            if (x < 0) x += 0xFFFF;
            x >>= 16;
            x -= 0x0C;
            ((__repair_record_effect*)effect)->field_4C = x;
            ((__repair_record_effect*)effect)->field_5C = -0x18000;
        }

        y = *(s32 *)(work + 0x0C);
        if (y < 0) y += 0xFFFF;
        y >>= 16;
        y -= 0x0A;
        ((__repair_record_effect*)effect)->field_54 = y;
        do { ((__repair_record_effect*)effect)->field_6C = 0; } while (0);
    }

    *(u16 *)(state + 4) = 0x3C;
    *(u8 *)((u8 *)obj + *(s16 *)((u8 *)obj + 0x22) * 2 + 0x19) = 0;
    ((void (*)(void *, void *))*(void **)gMainObjTimerCallbacks)((u8 *)obj + 0x18, (u8 *)obj + 0x22);
}
