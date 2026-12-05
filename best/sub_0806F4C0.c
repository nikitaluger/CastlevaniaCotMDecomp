extern s32 checkGlobalStateChange(void *);
extern void sub_080C31E0(void *, void *);
extern void sub_08071A20(void *, s32);
extern void setSpriteScreenPosition(void *, void *);
extern void startEffectTimer(void *, s32, void *);
extern void startScriptStep(void *, void *, s32);
extern u8 gMainWorkspace[];
extern s32 gScriptCmdCallbackTable;

typedef struct Rec_sub_0806F4C0_other {
    u8 pad0[0x38];
    void * m38;
} Rec_sub_0806F4C0_other;
typedef struct Rec_sub_0806F4C0_sprite {
    u8 pad0[0x2];
    u16 m2;
} Rec_sub_0806F4C0_sprite;
typedef struct Rec_sub_0806F4C0_p {
    u8 pad0[0x19];
    u8 m19;
} Rec_sub_0806F4C0_p;
void sub_0806F4C0(u8 *entity) {
    u8 *state;
    u8 *objectData;
    Rec_sub_0806F4C0_sprite *sprite;
    u8 *gw;
    u16 *modePtr;
    s32 v;
    Rec_sub_0806F4C0_other *other;
    u16 otherFlags;
    state = *(u8 **)(entity + 0x6C) + 4;
    objectData = state;
    sprite = *(u8 **)(entity + 0x38);

    if (checkGlobalStateChange(entity) != 0) return;
    if (--*(s32 *)(objectData + 0x10) != 0) return;

    do { gw = gMainWorkspace; } while (0);
    {
        u8 val;
        do { do { do { val = *(gw + 0x173A); } while (0); } while (0); } while (0);
        val = val - 0x10;
        if ((u8)val > 1) {
            sub_080C31E0(entity, *(void **)(entity + 0x24));
            return;
        }
    }

    sub_08071A20(entity, 2);

    modePtr = (u16 *)(entity + 0x84);
    if (*modePtr == 2) {
        *(s32 *)(objectData + 0) = *(s32 *)(gw + 0x1744);
    } else {
        *(s32 *)(objectData + 0) = *(s32 *)(gw + 0x1728);
    }
    if (*modePtr == 2) {
        *(s32 *)(objectData + 4) = (*(s32 *)(gw + 0x1748)) + 0xFFEC0000;
    } else {
        *(s32 *)(objectData + 4) = (*(s32 *)(gw + 0x172C)) + 0xFFEC0000;
    }

    setSpriteScreenPosition(sprite, objectData);

    *(u8 *)(state + 0x2A) |= 0x40;

    startEffectTimer(state + 0x2C, 0, (void *)0x08472A9C);

    other = *(u8 **)(entity + 0x28);
    if (((otherFlags = *(u16 *)(other->m38 + 2)) & 0x10) == 0) {
        sprite->m2 |= 0x10;
    } else {
        sprite->m2 &= 0xFFEF;
    }

    do { {
        u8 *dst;
        dst = *(u8 **)(state + 0x3C);
        dst[1] = *(u8 *)(gw + 0x1510) & 5;
    }

    if (*modePtr == 1) {
        v = (s32)0xFFFD0000;
        if ((sprite->m2 & 0x10) != 0)
            v = 0x30000;
    } else {
        v = 0x30000;
        if ((sprite->m2 & 0x10) != 0)
            v = (s32)0xFFFD0000;
    }
    *(s32 *)(objectData + 8) = v;
    *(s32 *)(state + 0x48) = -(v / 64);
    *(s32 *)(objectData + 0x10) = 0x20;
    *(s32 *)(objectData + 0x14) = 1; } while (0);

    {
        Rec_sub_0806F4C0_p *p;
        p = (void *) ((0x22 + *(s16 *)(entity + 0x22) * 2) + (s32) entity);
        p->m19 = 0;
    }
    { const s32 *gMainObjTimerCallbacks_ptr = &gScriptCmdCallbackTable; startScriptStep(entity + 0x18, entity + 0x22, *gMainObjTimerCallbacks_ptr); }
}
