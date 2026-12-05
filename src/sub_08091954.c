extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08091B68(s32);
extern void initSpriteGraphics(s32, s32, s32);
extern void setAnimationFrame(s32, s32, s32, s32);
extern s32 _call_via_r1(s32, s32);
extern s32 startScriptStep(s32, s32, s32);
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern u8 D_081005F4[];
extern u8 D_08100600[];
extern s32 gScriptCmdCallbackTable;

void sub_08091954(u8 *entity)
{
    u8 *sprite;
    u8 *state;
    u8 *animTrack;
    u8 *workspace;
    u8 *velocityPtr;
    s32 status;

    sprite = allocSpriteObject();
    if (sprite == 0)
        goto fail;
    *(u8 **)(entity + 0x38) = sprite;
    allocWorkSlot(entity, 0, 0x50, 0);
    state = *(u8 **)(entity + 0x3C);
    if (state == 0)
        goto fail;
    animTrack = state + 0x34;

    *(u32 *)(state + 8) = *(u32 *)(entity + 0x4C);
    *(u32 *)(state + 0xC) = *(u32 *)(entity + 0x5C);

    workspace = gMainWorkspace;
    {
        u8 *flagPtr;
        flagPtr = workspace;
        flagPtr += 0x18C2;
        *(u16 *)sprite = *(u16 *)sprite | *(u16 *)flagPtr;
    }
    *(u32 *)(sprite + 0x1C) = 0x8000000C;

    {
        u8 *coordTable;
        u8 *animIndexPtr;
        u32 coordIdx;
        u8 *baseX;
        u8 *baseY;
        s32 diffY;

        coordTable = gCameraState;
        animIndexPtr = workspace;
        animIndexPtr += 0x18A8;

        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        baseX = coordTable + 0x1278;
        *(u32 *)(sprite + 0x14) = *(u32 *)(state + 8) - ((*(u32 *)(baseX + coordIdx) + 0x8000) & 0xFFFF0000);

        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        baseY = coordTable + 0x127C;
        diffY = *(u32 *)(state + 0xC) - ((*(u32 *)(baseY + coordIdx) + 0xFFFF8000) & 0xFFFF0000);
        *(u32 *)(sprite + 0x18) = diffY;

        velocityPtr = state;
        velocityPtr += 0x48;
        status = sub_08091B68(diffY);
        *(s32 *)(state + 0x48) = status;
        if (status >= 0)
            goto tail;
fail:
        _call_via_r1((s32)entity, *(u32 *)(entity + 0x24));
        return;
tail:
        initSpriteGraphics((s32)sprite, (s32)animTrack, (s32)(D_081005F4 + status * 12));
        {
            u8 *frameTable;
            s16 frame;
            frameTable = D_08100600;
            frame = *(s16 *)(frameTable + *(u32 *)(state + 0x48) * 2);
            setAnimationFrame((s32)sprite, (s32)animTrack, (s32)frame, 1);
        }
    }

    *(u32 *)(state + 0x10) = *(u32 *)(entity + 0x7C);
    *(u32 *)(state + 0x14) = *(u32 *)(entity + 0x8C);
    *(u32 *)(velocityPtr + 4) = *(u32 *)(entity + 0x9C);
    *(u16 *)(entity + 2) |= 0x80 << 5;

    {
        s16 tmp;
        u8 *p;
        u8 command;
        s16 slot;
        s32 off;
        u8 *addr;

        tmp = *(s16 *)(entity + 0x22);
        *(u8 *)(entity + 0x19 + tmp * 2) = 0;
        {
            s32 *dispatchTable = &gScriptCmdCallbackTable;
            startScriptStep((s32)(entity + 0x18), (s32)(entity + 0x22), *dispatchTable);
        }
        slot = *(s16 *)(entity + 0x22);
        p = (u8 *)((u32)slot * 2 + (u32)entity);
        *(u8 *)(p + 0x19) = *(u8 *)(p + 0x19) + 1;
        slot = *(s16 *)(entity + 0x22);
        off = slot * 2;
        addr = entity;
        addr += 0x18;
        addr = addr + off;
        command = *addr;
        _call_via_r1((s32)entity, *(u32 *)(*(u32 *)(entity + 0x14) + command * 4));
    }
}
