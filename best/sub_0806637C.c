void sub_0806637C(void *entity)
{
    struct WS2 {
        u8 _0[0x14ED];
        u8 state;
        u8 _14EE[6];
        u32 f14F4, f14F8, f14FC, f1500;
        u8 _1504[0x314];
        u32 f1818;
        u8 _181C[0x20];
        u32 f183C;
        u8 _1840[8];
        u32 f1848;
    };
    struct GS2 {
        u8 _0[0x304];
        u8 b304;
        u8 b305;
        u8 _306;
        u8 b307;
        u8 b308;
    };
    struct ST2 {
        u8 _0[4];
        u32 f4;
        u8 _8[0xB4];
        u32 fBC;
        u8 _C0[0x68];
        u8 b128;
        u8 _129[3];
        u8 b12C;
    };
    extern struct WS2 gMainWorkspace;
    extern struct GS2 gGameStatus;
    extern u8 D_080E1630[];
    extern u8 D_080E0BC8[];
    extern void (*gScriptStepCallbacks[])(void *, s32, s32);
    extern s32 syncViewPosition(void *, void *);
    extern void resetActionResultState(void *, void *, void *, void *);
    extern void sub_0806AB04(void *, void *, void *, void *);
    extern void sub_0806A884(void *, void *);
    extern s32 stepDelayTimer(void *, void *);
    extern void resetActorForm(void *, void *);
    extern s32 sub_08084D10(void *, void *, void *);
    extern void sub_0806C6B0(void *, void *, void *, void *);

    struct ST2 *state = *(struct ST2 **)((u8 *)entity + 0x6C);
    u8 *actor = (u8 *)&state->f4;
    void *sprite = *(void **)((u8 *)entity + 0x38);
    struct GS2 *gs = &gGameStatus;
    u8 *delay;
    u32 *p;
    s32 v305, v304, computed, tmp;
    s32 result;
    u32 *temp;
    u32 temp2;

    if (syncViewPosition(actor, actor) != 0)
        return;
    resetActionResultState(entity, sprite, actor, actor);
    sub_0806AB04(entity, sprite, actor, actor);
    sub_0806A884(sprite, actor);
    delay = (u8 *)state + 0x2C;
    if (stepDelayTimer(delay, sprite) != 0)
        goto late;
    resetActorForm(sprite, actor);
    stepDelayTimer(delay, sprite);

    gMainWorkspace.f183C = 0x100;
    gMainWorkspace.f1818 = 1;
    v305 = gs->b305;
    v304 = gs->b304;
    computed = v305 * 16 + v304;
    gMainWorkspace.state = computed;
    gMainWorkspace.f1848 &= 0xB601FFFF;

    result = 0x28;
    if (gs->b307 == result || (gs->b308 == 0x28 && (u8)computed == 0xAA)) {
        temp = (u32 *)D_080E1630;
        state->b12C = 1;
        do { p = temp; } while (0);
    } else {
        state->b128 = 0;
        v305 = gs->b305;
        temp2 = (u32)D_080E0BC8 + v305 * 15;
        v304 = gs->b304;
        tmp = temp2;
        do { do { do { p = (u32 *)(tmp + 8 * (tmp + 2 * v304)); } while (0); } while (0); } while (0);
    }

    {
        u32 *dst;
        u32 x;
  u32 x_web;
        dst = (u32 *)0x040000D4;
        dst[0] = p[0];
        dst[1] = p[1];
        do { do { do { x = p[2]; } while (0); } while (0); } while (0);
        dst[2] = ((s32)(x + (x >> 31)) >> 1) | 0x80000000;
        dst[0] = p[3];
        dst[1] = p[4];
        do { do { do { x_web = p[5]; } while (0); } while (0); } while (0);
        dst[2] = ((s32)(x_web + (x_web >> 31)) >> 1) | 0x80000000;
    }

    {
        u32 off;
        u8 *ws;
        off = 0x14F4;
        do { ws = (u8 *)&gMainWorkspace; } while (0);
        *(u32 *)(ws + off) = 0;
        off += 4;
        *(u32 *)(ws + off) = 0;
        off += 4;
        *(u32 *)(ws + off) = 0;
        *(u32 *)(ws + (0xA8 << 5)) = 0;
    }
    *(u32 *)(actor + 0xB8) = 0;

    result = sub_08084D10(entity, sprite, actor);
    *(u32 *)(actor + 0xC4) = (u16)result;
    do { {
        s32 slot;
        slot = *(s16 *)((u8 *)entity + 0x22);
        *(u8 *)((u8 *)actor + 0xC4 + slot * 2 + 0x19) = 0;
        (*gScriptStepCallbacks)((u8 *)entity + 0x18, slot, slot);
    } } while (0);
late:
    sub_0806C6B0(entity, sprite, actor, sprite);
}
