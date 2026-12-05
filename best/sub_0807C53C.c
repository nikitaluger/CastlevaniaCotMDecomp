s32 applyAreaEffectBehavior(void *, void *, void *);
u8 turnHeadingToward(void *, s32, s32, void *);
void setDirectionVector(void *, u8);
s32 stepDelayTimer(void *, s32);
void setSpriteScreenPosition(void *, void *);
void *spawnVariant2Effect(s32, s32, u16);
void _call_via_r1(void *, void *);
s32 sub_08016A2C(void);

struct __rows_table_8 { struct { u32 m0; u32 m4; } e[1]; };
void sub_0807C53C(void *self_in)
{
  void * self;
    u8 *s;
    u8 *comp;
    u8 *ctx;
    u8 *stateObj;

    u32 arg1;
    s32 arg2;
    s32 arg2_1;
    
    u32 base;
    u8 *p;
    u8 *p_entry;
    s32 r3v;
  u32 upd4;
    s = (u8 *)self_in;
    comp = *(u8 **)(s + 0x6C);
    ctx = comp + 4;
  self = self_in;
    stateObj = *(u8 **)(s + 0x38);
    arg1 = 0;
    arg2 = 0;
    base = 0;
    r3v = 0;

    if (applyAreaEffectBehavior(self, stateObj, ctx) != 0)
        goto Lreturn;

    *(u32 *)(ctx + 0x10) += 1;

    if (*(u8 **)(ctx + 0x4C) != 0)
    {
        p_entry = *(u8 **)(ctx + 0x4C);
        if (p_entry[1] != comp[0x54])
        {
            *(u32 *)(ctx + 0x4C) = 0;
        }
    }

    if (*(u32 *)(ctx + 0x4C) != 0)
        goto L608;

    *(u32 *)(ctx + 0x24) = 0x084E3AF8;

    do { {
        u32 global;
        u16 flags;
        u32 table;
        u32 idx;
        global = *(volatile u32 *)(0x02025FF0 + 0x00001728);
        flags = *(volatile u16 *)(0x02025FF0 + 0x00001738);
        table = 0x080E4ED4;
        if (flags & 0x10)
        {
            idx = (*(u32 *)(ctx + 0x10) >> 7) & 0x0F;
            p = (void *) *(u32 *)0x02025FF0; arg2 = (u32) p + (((struct __rows_table_8 *)table)->e[idx].m4);
            arg1 = global - (((struct __rows_table_8 *)table)->e[idx].m0);
        }
        else
        {
            arg1 = global + (((struct __rows_table_8 *)table)->e[idx].m0);
            arg2 = *(u32 *)(0x02025FF0 + 0x0000172C) + (((struct __rows_table_8 *)table)->e[idx].m4);
        }
        base = arg1;
    } } while (0);

    goto L610;

L608:
    *(u32 *)(ctx + 0x24) = 0x084E3B14;
    arg1 = *(u32 *)(stateObj + 0x0C);
    arg2 = *(u32 *)(stateObj + 0x10);

L610:
    turnHeadingToward(ctx, arg1, arg2, ctx + 0x40);

    {
        u32 r4v;
        s32 r1v;
        s32 r3v2;

        if (*(s32 *)ctx < (s32)arg1)
            r4v = arg1 - *(u32 *)ctx;
        else
            r4v = *(u32 *)ctx - arg1;

        r3v2 = (s32)(*(u32 *)(ctx + 0x40)) << 6;
        do { do { r1v = (s32)(*(u32 *)(ctx + 0x04)) - (s32)arg2; } while (0); } while (0);

        if (r1v < 0)
        {
            s32 r0v;
            do { do { r0v = r4v + (s32)arg2 - (s32)(*(u32 *)(ctx + 0x04)); } while (0); } while (0);
            if (r3v2 - 0x14 < r0v)
            {
                arg2 = ((u32)r1v >> 1); *(u32 *)(ctx + 0x40) = arg2 + 0x00001000;
                if (*(u32 *)(ctx + 0x40) > 0x00080000)
                    *(u32 *)(ctx + 0x40) = 0x00080000;
                goto L674;
            }
        }
        else
        {
            s32 r0v;
            r0v = r4v + r1v;
            if (r3v2 < r0v)
            {
                *(u32 *)(ctx + 0x40) = *(u32 *)(ctx + 0x40) + 0x00001000;
                if (*(u32 *)(ctx + 0x40) > 0x00080000)
                    *(u32 *)(ctx + 0x40) = 0x00080000;
                goto L674;
            }
        }
    }

L662:
    (void)0;

L674:
    setDirectionVector(ctx, *(u8 *)(ctx + 0x44));

    {
        s32 a;
        
        a = (s32)(*(u32 *)(ctx + 0x40) >> 8);
        r3v = (s32)(*(u32 *)(ctx + 0x08)) * a;
        if (r3v < 0)
        {
s32 __repair_branch_prod_0;
__repair_branch_prod_0 = r3v;

            __repair_branch_prod_0 = (__repair_branch_prod_0 + 0xFF) >> 8;
            *(s32 *)ctx += __repair_branch_prod_0;
        }

        arg2 = a * (s32)(*(u32 *)(ctx + 0x0C));
        if (arg2 < 0)
        {
            arg2_1 = (arg2 + 0xFF) >> 8;
            *(s32 *)(ctx + 0x04) += arg2_1;
        }
    }

    p = *(u8 **)(ctx + 0x2C);
    {
        u16 r2v;
        r2v = *(u16 *)(p + 0x14);
        if ((r2v & 1) != 0 && (r2v & 2) == 0)
        {
            u8 *tableBase;
            u8 aByte;
            u32 idxr2;
            tableBase = (u8 *)0x02025368;
            aByte = tableBase[0x304];
            idxr2 = 12 * (aByte - 1) + 120 * (((u8) (tableBase[0x305])) - 1);
            upd4 = *(u32 *)(tableBase + 0x2CC);
            upd4 -= *(u32 *)(0x080E47EC + idxr2);
            *(u32 *)(tableBase + 0x2CC) = upd4;
            *(u16 *)(p + 0x14) = 0;
        }
    }

L6fe:
    if (*(u32 *)(ctx + 0x4C) != 0)
        goto L77c;

    {
        r3v = sub_08016A2C();
        if (r3v != 0)
        {
            s32 r2v;
            r2v = *(s32 *)ctx - *(s32 *)(r3v + 0x0C);
            if (r2v < 0)
                goto L73c;
            if (r2v > 0x003FFFFF)
                goto L79e;
            goto L744;
        }
        goto L79e;
    }

L73c:
    {
        s32 r1v;
        do { r1v = *(s32 *)(r3v + 0x0C) - *(s32 *)ctx; } while (0);
        if (r1v > 0x003FFFFF)
            goto L79e;
    }

L744:
    {
        s32 r2v;
        { u8 *__fence_ctx; do { __fence_ctx = ctx; } while (0); arg2_1 = *(s32 *)(r3v + 0x10); r2v = *(s32 *)__fence_ctx - arg2_1; }
        if (r2v < 0)
            goto L75c;
        if (r2v > 0x003FFFFF)
            goto L764;
        goto L79e;
    }

L75c:
    {
        s32 r1v;
        r1v = *(s32 *)(r3v + 0x10) - *(s32 *)ctx;
        if (r1v > 0x003FFFFF)
            goto L79e;
    }

L764:
    *(u32 *)(ctx + 0x4C) = (u32)r3v;
    *(u8 *)(ctx + 0x50) = *(u8 *)(r3v + 1);
    *(u32 *)(base + 0x40) = 0x00040000;
    goto L79e;

L77c:
    {
        u32 r0v;
        if ((*(s32 *)(stateObj + 0x14)) > 0x00F80000)
        {
          r0v = 0x000001F0;
        }
        else
        {
            r0v = 0x00000280;
            if (!(*(s32 *)(stateObj + 0x18) > 0x00A00000))
            {
                r0v = 0;
            }
        }
        *(u32 *)(base + 0x4C) = r0v;
        *(u32 *)(p + 0x4C) = r0v;
    }

L79e:
    { u16 __repair_narrow;
 *(u16 *)stateObj = (u16) (*(u16 *)(0x02025FF0 + 0x000018C2)); }
    {
        if ((*(u16 *)(0x02025FF0 + 0x00001738)) & 0x10)
        {
            *(u16 *)stateObj = *(u16 *)stateObj | 0x0010;
        }
        else
        {
            *(u16 *)stateObj = *(u16 *)(stateObj + 2) & 0xFFEF;
        }
    }
    stepDelayTimer(ctx + 0x1C, (s32)(u32)stateObj);
    setSpriteScreenPosition(stateObj, ctx);
    if (*(u8 *)(0x02025FF0 + 0x000014ED) != 0x82)
    {
        spawnVariant2Effect(*(s32 *)ctx, *(s32 *)(ctx + 0x04), 0);
        _call_via_r1(self, *(void **)(s + 0x24));
    }

Lreturn:
    return;
}
