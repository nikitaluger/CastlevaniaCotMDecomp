
extern s32 sub_08015BA8(void *node, s32 a0, s32 a1, s32 a2, s32 a3,
                        s32 *p4C, s32 *p50, void *res, u16 mask);
extern void sub_0801604C(void *cand);

typedef struct {
    u16 mask;
    u16 field2;
    s32 field4;
    s32 field8;
    s32 fieldC;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 *field1C;
} Cand;

typedef struct {
    u16 flags;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Out;

typedef struct {
    u16 field0;
    s32 field4;
    s32 field8;
    s32 fieldC;
    s32 field10;
    s32 field14;
} Res;

typedef struct Node {
    u8 pad0[4];
    s16 cx;
    s16 cy;
    s16 hx;
    s16 hy;
    u8 padC[4];
    u8 *owner;
    struct Node *next;
} Node;

s32 probeEntityCollision(s32 a0, s32 a1, s32 a2, s32 a3, u16 mask, Out *out)
{
    Cand cand;
    Res res;


    s32 s4C;
    s32 s50;
    s32 y2;
    s32 nx1;
    s32 nx2;
    s32 px1;
    s32 px2;
    s32 py2;
    Node *node;
    Node *prev;
    u8 *impl;
    s32 t;

    out->w = 0;
    out->z = 0;
    out->y = 0;
    out->x = 0;
    out->flags = 0;
    prev = 0;
    node = *(Node **)0x0201E8A0;
    if (node == 0)
        goto done;

    do {
        if (sub_08015BA8(node, a0, a1, a2, a3, &s4C, &s50, &res, mask) == 0)
            goto next;

        cand.mask = mask;
        cand.field2 = res.field0;
        cand.field4 = a0;
        cand.field8 = a1;
        cand.fieldC = s4C;
        cand.field10 = s50;
        cand.field14 = a2;
        cand.field18 = a3;
        cand.field1C = &res.field4;

        impl = *(u8 **)(node->owner + 0x9C);
        if (impl == 0)
            sub_0801604C(&cand);
        else
            ((void (*)(u8 *, Cand *))impl)(node->owner, &cand);

        if (prev == 0) {
            out->flags |= res.field0;
            out->x = res.field4;
            out->y = res.field8;
            prev = node;
            goto next;
        }

        y2 = (node->cx - node->hx); nx1 = y2 << 16;
        nx2 = (node->cx + node->hx) << 16;
        y2 = (node->cy + node->hy) << 16;
        px1 = (prev->cx - prev->hx) << 16;
        px2 = (prev->cx + prev->hx) << 16;
        py2 = (prev->cy + prev->hy) << 16;

        if (a2 > 0) {
            if (res.field4 > out->x)
                goto skipx;
        } else {
            if (res.field4 < out->x)
                goto skipx;
        }
        out->flags |= res.field0;
        out->x = res.field4;
skipx:
        if (a3 > 0) {
            if (res.field8 > out->y)
                goto next;
            out->flags |= res.field0;
            out->y = res.field8;
            goto next;
        }
        if (a2 > 0) {
            if (a0 >= nx1)
                goto keepy;
            if (a0 >= px1)
                goto keepy;
            if (y2 > py2) {
                if (nx1 > px1)
                    goto next;
                out->flags = (out->flags | res.field0) & 0xFF77;
                out->y = res.field8;
                prev = node;
                goto next;
            }
            if (nx1 < px1)
                goto next;
            goto keepy;
        }
        if (a2 >= 0)
            goto keepy;
        if (a0 < nx2)
            goto keepy;
        if (a0 < px2)
            goto keepy;
        if (y2 > py2) {
            if (nx2 < px2)
                goto next;
            out->flags = (out->flags | res.field0) & 0xFF77;
            out->y = res.field8;
            prev = node;
            goto next;
        }
        if (nx2 > px2)
            goto next;
keepy:
        if (res.field8 < out->y)
            goto next;
        out->flags |= res.field0;
        out->y = res.field8;
        goto next;
accept:
        prev = node;
next:
        node = node->next;
    } while (node != 0);

done:
    t = out->flags;
    return t != 0 ? 1 : 0;
}
