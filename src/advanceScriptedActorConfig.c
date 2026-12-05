extern s32 checkGlobalStateChange(void *, void *, void *);
extern void setSpriteScreenPosition(void *, void *);
extern s32 stepDelayTimer(void *, void *);
extern void sub_080C31E0(void *, void *);
extern u8 D_080E01A0[];
extern u8 gMainWorkspace[];

/* One frame of a scripted actor driven by a config table: check global state, apply position offsets from the config, then either step a delay timer or count down and abort. */ void advanceScriptedActorConfig(u8 *entity)
{
    u8 *subObj = *(u8 **)(entity + 0x6C);
    u8 *obj = subObj + 4;
    u8 *ctx = *(u8 **)(entity + 0x38);
    u8 *pos = obj;
    u8 *config;
    u32 idx;
    u16 a;
    u16 b;

    if (checkGlobalStateChange(entity, ctx, pos) != 0)
        return;
    idx = *(u32 *)(entity + 0x7C) & 0xFFFF;
    config = D_080E01A0 + (idx << 5);
    idx = *(u32 *)(config + 8);
    switch (idx) {
    case 0:
        setSpriteScreenPosition(ctx, pos);
        break;
    case 1: {
        u8 *p = *(u8 **)(entity + 0x28);
        u8 *q = *(u8 **)(p + 0x38);
        *(u32 *)(ctx + 0x14) = *(u32 *)(q + 0x14);
        *(u32 *)(ctx + 0x18) = *(u32 *)(q + 0x18);
        break;
    }
    }
    {
        u32 off = 0x18C2;
        if (off == 0) off = 0;
        *(u16 *)(ctx + 0) = *(u16 *)(gMainWorkspace + off);
    }
    a = *(u16 *)(config + 0x18);
    b = *(u16 *)(ctx + 4);
    *(u16 *)(ctx + 4) = a + b;
    a = *(u16 *)(config + 0x1A);
    b = *(u16 *)(ctx + 6);
    *(u16 *)(ctx + 6) = a + b;
    if (*(s32 *)(config + 0x14) < 0) {
        if (stepDelayTimer(obj + 0x20, ctx) == 0)
            sub_080C31E0(entity, *(void **)(entity + 0x24));
    } else {
        stepDelayTimer(obj + 0x20, ctx);
        if (--*(s32 *)(pos + 0x10) == 0)
            sub_080C31E0(entity, *(void **)(entity + 0x24));
    }
}
