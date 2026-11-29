extern void setObjectAnimation(s32, void *, s16, u8);
extern void copyPoseAttrs(void *, void *);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern s16 gKind64PoseAnimIds[][2];
extern u8 D_08102524[];

void updateKind64EffectVariant1(u8 *arg0) {
    u16 c10 = 0x10;
    u8 *gfx;
    u8 *target;
    u8 *p34;
    u8 *pose;
    u32 idx;
    u8 *camera;
    u8 *workspace;
    u8 *xTable;
    u8 *yTable;
    u32 scrollX;
    u32 scrollY;

    gfx = *(u8 **)(arg0 + 0x38);
    target = *(u8 **)(arg0 + 0x3C);
    p34 = target + 0x34;
    *(u32 *)(target + 8) = *(u32 *)(arg0 + 0x5c);
    *(u32 *)(target + 0xc) = *(u32 *)(arg0 + 0x6c);

    if ((s8)arg0[0x54] == 1)
        *(u16 *)(gfx + 2) = *(u16 *)(gfx + 2) | c10;
    else
        *(u16 *)(gfx + 2) = *(u16 *)(gfx + 2) & 0xFFEF;

    if (arg0[0x58] == 0 || arg0[0x50] != 0)
        *(u8 *)(*(u8 **)(target + 0x28) + 1) = 0;
    else
        *(u8 *)(*(u8 **)(target + 0x28) + 1) = 5;

    {
        struct SpriteAttr { u8 _0[2]; u16 attr; };
        struct SpriteAttr *sa = (struct SpriteAttr *)gfx;
        if (arg0[0x58] != 0)
            sa->attr &= 0xFBFF;
        else
            sa->attr |= 0x400;
    }

    {
        s16 (*tbl)[2] = gKind64PoseAnimIds;
        idx = *(u32 *)(arg0 + 0x7c);
        setObjectAnimation((s32)gfx, p34, tbl[idx][0], 0);
    }
    pose = *(u8 **)(target + 0x28);
    copyPoseAttrs(pose, D_08102524 + (*(u32 *)(arg0 + 0x7c) << 3));

    camera = gCameraState;
    workspace = gMainWorkspace;
    workspace += 0x18A8;
    idx = ((u32)*workspace + 1) * 0x40;
    xTable = camera + 0x1278;
    scrollX = *(u32 *)(xTable + idx);
    *(u32 *)(gfx + 0x14) = *(u32 *)(target + 8) - ((scrollX + 0x8000) & 0xFFFF0000);

    idx = ((u32)*workspace + 1) * 0x40;
    yTable = camera + 0x127C;
    scrollY = *(u32 *)(yTable + idx);
    *(u32 *)(gfx + 0x18) = *(u32 *)(target + 0xc) - ((scrollY + 0xFFFF8000) & 0xFFFF0000);
}
