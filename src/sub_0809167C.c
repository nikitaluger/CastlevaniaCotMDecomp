extern void *allocSpriteObject(void);
extern void allocWorkSlot(u8 *, s32, s32, s32);
extern s32 sub_08091890(s32, s32);
extern void sub_080C31E0(void *, void *);
extern void sub_0801131C(void *, void *, u8 *);
extern void setAnimationFrame(void *, void *, s16, s32);
extern void invokeScriptStep(u8 *, u8 *, u32);
extern u32 D_08671BB0[];
extern u8 gCameraState[];
extern u8 gMainWorkspace[];

void sub_0809167C(u8 *entity)
{
    u8 *view;
    u8 *motion;
    u8 *animTable;
    u8 *workspace;
    u8 *velocityPtr;

    view = allocSpriteObject();
    if (view == 0) goto abort;
    *(u8 **)(entity + 0x38) = view;
    allocWorkSlot(entity, 0, 0x50, 0);
    motion = *(u8 **)(entity + 0x3C);
    if (motion == 0) goto abort;
    animTable = motion + 0x34;

    *(u32 *)(motion + 8) = *(u32 *)(entity + 0x4C);
    *(u32 *)(motion + 0xC) = *(u32 *)(entity + 0x5C);

    workspace = gMainWorkspace;
    {
        u8 *flagPtr;
        flagPtr = workspace;
        flagPtr += 0x18C2;
        *(u16 *)view = *(u16 *)view | *(u16 *)flagPtr;
    }
    *(u32 *)(view + 0x1C) = 0x8000000C;

    {
        u8 *animIndexPtr;
        u8 *coordTable;
        u32 coordIdx;
        u8 *baseX;
        u8 *baseY;
        s32 mask2;
        s32 diffY;
        s32 status;

        coordTable = gCameraState;
        animIndexPtr = workspace;
        animIndexPtr += 0x18A8;

        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        baseX = coordTable + 0x1278;
        *(u32 *)((u8 *)view + 0x14) = *(u32 *)(motion + 8) - ((*(u32 *)(baseX + coordIdx) + 0x8000) & 0xFFFF0000);

        coordIdx = ((u32)*animIndexPtr + 1) * 0x40;
        baseY = coordTable + 0x127C;
        mask2 = (*(u32 *)(baseY + coordIdx) + 0xFFFF8000) & 0xFFFF0000;
        diffY = *(u32 *)(motion + 0xC) - mask2;
        *(u32 *)((u8 *)view + 0x18) = diffY;

        velocityPtr = motion;
        velocityPtr += 0x48;
        status = sub_08091890(diffY, mask2);
        *(s32 *)(motion + 0x48) = status;
        if (status >= 0) goto tail;
abort:
        sub_080C31E0(entity, *(void **)(entity + 0x24));
        goto done;
tail:
        {
            s32 step;
            step = status * 12;
            sub_0801131C(view, animTable, (u8 *)0x081005D0 + step);
        }
        {
            s16 w;
            extern s16 D_081005E8[];
            u8 *p;
            u8 *tbl;
            p = entity;
            p += 0x74;
            tbl = (u8 *)D_081005E8;
            w = *(s16 *)(tbl + (*(s16 *)p + *(s32 *)(motion + 0x48) * 3) * 2);
            setAnimationFrame(view, animTable, w, 1);
        }
    }

    *(u32 *)(motion + 0x10) = *(u32 *)(entity + 0x7C);
    *(u32 *)(motion + 0x14) = *(u32 *)(entity + 0x8C);
    *(u32 *)(velocityPtr + 4) = *(u32 *)(entity + 0x9C);
    *(u16 *)(entity + 2) = *(u16 *)(entity + 2) | 0x1000;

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
            u32 *dispatchTable;
            dispatchTable = D_08671BB0;
            invokeScriptStep(entity + 0x18, entity + 0x22, dispatchTable[0]);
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
        ((void (**)(u8 *))*(u32 *)(entity + 0x14))[command](entity);
    }
done:
    return;
}
