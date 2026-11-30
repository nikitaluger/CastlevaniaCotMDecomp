extern s32 isGameStatusFlagSet(s32);
extern u8 gSpawnRecs[];
extern u8 D_02027850[];
extern u8 D_02027858[];
extern u8 D_02027870[];
extern void *gMainObjTimerCallbacks[];
extern u8 gCameraState[];
extern u8 gMainWorkspace[];
extern void *gActiveObjectId[];
extern void *sub_0805FB88(void);
extern void *sub_0805FB5C(void);
extern void *sub_080070B4(void *, s32);
extern void *sub_08007624(void *, s32);
typedef void (*TimerCallback)(s32, s32, s32, s32, s32, s32);

void sub_0805F590(u8 *obj)
{
    u8 *state = *(u8 **)(obj + 0x3c);
    s32 count = 0;
    u8 *item = *(u8 **)state;
    u8 *buf = gSpawnRecs;
    s32 bounds[6];
    u32 i;
    u8 *entBuf;
    void *cb;
    void *defCb;
    void *ent;

    while (!(*(u16 *)(item + 0xa) & 0x8000))
    {
        u16 flags = *(u16 *)(item + 0xa);
        u16 id = *(u16 *)(item + 8);
        s32 add;
        if (id == 0)
            add = 1;
        else if (!(flags & 0x200))
            add = isGameStatusFlagSet(id) != 0;
        else
            add = isGameStatusFlagSet(id) == 0;
        if (add)
        {
            *(u16 *)buf = 8;
            *(u8 **)(buf + 4) = item;
            buf += 8;
            count++;
        }
        item += 0xc;
    }
    *(u16 *)(state + 4) = count;

    {
        u32 k = *(u8 *)(gMainWorkspace + 0x18a8) + 1;
        u32 off = k << 6;
        s32 vy = *(s32 *)(gCameraState + 0x1278 + off);
        s32 y, vx, x;
        if (vy < 0)
            vy += 0xffff;
        y = vy >> 16;
        vx = *(s32 *)(gCameraState + 0x127c + off);
        if (vx < 0)
            vx += 0xffff;
        x = vx >> 16;
        bounds[0] = y - 0x40;
        bounds[1] = y + 0x130;
        bounds[2] = x - 0x40;
        bounds[3] = x + 0x120;
        bounds[4] = (s32)(obj + 0x18);
        bounds[5] = (s32)(obj + 0x22);
    }

    defCb = sub_0805FB88;
    for (i = 0; i < (u16)(*(u16 *)(state + 4)); i++)
    {
        u16 kind;
        entBuf = gSpawnRecs + i * 8;
        item = *(u8 **)(gSpawnRecs + 4 + i * 8);
        if (!(*(u16 *)(item + 0xa) & 0x100))
        {
            s16 ax = *(s16 *)item;
            s16 ay = *(s16 *)(item + 2);
            if (ax < bounds[0] || ax > bounds[1] || ay < bounds[2] || ay > bounds[3])
                continue;
        }
        kind = *(u16 *)(item + 4);
        if ((u16)(kind - 0x1ea) <= 0x16)
            cb = *(void **)D_02027858;
        else if ((u16)(kind - 0x86) > 0x15b)
        {
            if ((u16)(kind - 0x1e2) <= 7)
                cb = *(void **)D_02027870;
            else if (kind == 0x80)
                cb = *(void **)D_02027850;
            else
                continue;
        }
        else
        {
            cb = *(void **)gActiveObjectId;
            if ((u16)(kind - 0x10074) > 0x69)
            {
                ent = sub_08007624(cb, kind);
                if (ent != 0)
                {
                    *(u8 **)(ent + 0xac) = entBuf;
                    *(void **)(ent + 0x24) = sub_0805FB5C;
                    *(u16 *)entBuf &= ~1;
                }
                continue;
            }
        }
        ent = sub_080070B4(cb, kind);
        if (ent != 0)
        {
            *(u8 **)(ent + 0xac) = entBuf;
            *(void **)(ent + 0x24) = defCb;
            *(u16 *)entBuf &= ~1;
        }
    }

    {
        u8 *p = obj;
        s16 idx = *(s16 *)(p + 0x22);
        *(u8 *)(obj + 0x19) = 0;
        ((TimerCallback) *(void **)gMainObjTimerCallbacks)(bounds[4], bounds[5], 0, 0, 0, 0);
    }
}
