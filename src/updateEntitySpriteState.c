struct S_02025FF0_18A8 { u8 _0[0x18A8]; u8 v; };
extern struct S_02025FF0_18A8 gMainWorkspace;
extern u8 gCameraState[];

/* Updates sprite attributes, flip, and screen position from entity state. */ void updateEntitySpriteState(void *actor) {
    u8 *self = (u8 *)actor;
    u8 *sprite = *(u8 **)(self + 0x38);
    u8 *state = *(u8 **)(self + 0x3C);
    u16 c10 = 0x10;

    *(u32 *)(state + 8) = *(u32 *)(self + 0x5C);
    *(u32 *)(state + 0xC) = *(u32 *)(self + 0x6C);

    if ((s8)self[0x54] == 1) {
        *(u16 *)(sprite + 2) = c10 | *(u16 *)(sprite + 2);
    } else {
        *(u16 *)(sprite + 2) = 0xFFEF & *(u16 *)(sprite + 2);
    }

    {
        u8 *p58 = self + 0x58;
        u8 *p50 = self + 0x50;
        if (*p58 == 0 || *p50 != 0) {
            *(u8 *)(*(u8 **)(state + 0x28) + 1) = 0;
        } else {
            *(u8 *)(*(u8 **)(state + 0x28) + 1) = 5;
        }
    }

    {
        struct SpriteAttr { u8 _0[2]; u16 attr; };
        struct SpriteAttr *sa = (struct SpriteAttr *)sprite;
        if (self[0x58] != 0) {
            sa->attr = 0xFBFF & sa->attr;
        } else {
            sa->attr = 0x400 | sa->attr;
        }
    }

    if (self[0x50] == 0) {
        *(u16 *)(sprite + 8) = *(u32 *)(self + 0x7c);
    }

    {
        u8 *base = gCameraState;
        u32 off = (gMainWorkspace.v + 1) * 0x40;
        u8 *camX = base + 0x1278;
        *(s32 *)(sprite + 0x14) = *(s32 *)(state + 0x08) - ((*(s32 *)(camX + off) + 0x8000) & 0xFFFF0000);
    }
    {
        u8 *base = gCameraState;
        u32 off = (gMainWorkspace.v + 1) * 0x40;
        u8 *camY = base + 0x127C;
        *(s32 *)(sprite + 0x18) = *(s32 *)(state + 0x0C) - ((*(s32 *)(camY + off) + 0xFFFF8000) & 0xFFFF0000);
    }
}
