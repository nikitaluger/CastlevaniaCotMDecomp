typedef struct Spawned Spawned;
typedef struct Parent7 Parent7;
typedef struct Actor Actor;

struct Spawned {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    void *f10;
    u32 f14;
    u16 f16;
    u16 f18;
};

struct Parent7 {
    u8 pad00[0x18];
    void *f18;
    u8 pad1C[0x10];
    Spawned *f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
};

struct Actor {
    u8 pad00[0x14];
    u32 *list;
    u8 f18;
    u8 f19;
    u8 pad1A[0x08];
    s16 idx;
    void *f24;
    u8 pad28[0x10];
    void *f38;
    u8 pad3C[0x30];
    void *f6C;
    u8 pad70[0x2C];
    u32 f9C;
};

extern u8 D_02025FF0[];
extern u8 D_02025368[];

void *sub_08016190(void *a, void *b, void *c);
void sub_0806D2D0(void *a);
u16 sub_0806D62C(u16 a, u16 b);
void sub_08003A6C(void *a, s32 b, u32 c);
s32 sub_080C36E4(s32 a, s32 b);
void sub_080C31E4(void *a, void *b, void *c);
void sub_080C31E0(void *a, u32 b);

static inline void sub_08081178_step(Actor *arg0, u8 *groupBase, Parent7 *p, u8 *sprite, u8 *params, Spawned *result, u8 *slot_in)
{
  u8 *slot = slot_in;
  u8 *tbl;
  tbl = (u8 *)(0x080E5BB8 + (*(u32 *)slot & 1) * 8);
  result->f1 = D_02025FF0[0x1510] & 1;
  p->f3C = 0;
  p->f2C->f2 = 2;
  p->f2C->f3 = 8;
  p->f2C->f4 = *(u8 *)(params + 0x304);
  p->f2C->f6 = 0x0E;
  p->f2C->f8 = 0x0E;
  p->f2C->fA = 0;
  p->f2C->fC = 0;
  p->f2C->fE = sub_0806D62C(*(u16 *)(params + 0x2E2), *(u16 *)tbl);
  p->f2C->f16 = 0x1E;
  p->f2C->f18 = 0x70;
  p->f2C->f10 = sprite;
  p->f18 = arg0->f24;
  arg0->f24 = (void *)0x0808449C;
  *(u32 *)(sprite + 0x24) = 0x084F0914;
  sub_08003A6C(groupBase + 0x20, 0, *(u32 *)(tbl + 4));
  *(u32 *)(sprite + 0x14) = *(u32 *)((u8 *)0x080E5B6C + (sub_080C36E4(*(u32 *)slot, 0x0C) << 2));
  *(u32 *)(sprite + 0x18) = *(u32 *)((u8 *)0x080E5B9C + (sub_080C36E4(*(u32 *)slot, 7) << 2));
}

void sub_08081178(Actor *arg0)
{
    u8 *groupBase;
    Parent7 *p;
    u8 *sprite;
    u8 *params;
    Spawned *result;
    Parent7 *temp;

    groupBase = arg0->f6C;
    temp = (Parent7 *)(groupBase + 4);
    p = temp;
    sprite = arg0->f38;
    params = D_02025368;
    result = (Spawned *)sub_08016190(groupBase, sprite, params);
    p->f2C = result;
    if (result == 0) {
        sub_0806D2D0(arg0);
        return;
    }
    p->f30 = 0;
    p->f34 = 0;
    p->f38 = 0;
    sub_08081178_step(arg0, groupBase, p, sprite, params, result, (u8 *)arg0 + 0x9C);
    (&arg0->f19)[arg0->idx * 2] = 0;
    sub_080C31E4(&arg0->f18, &arg0->idx, *(void **)0x08671BB0);
    (&arg0->f19)[arg0->idx * 2] += 1;
    sub_080C31E0(arg0, *(u32 *)((u8 *)arg0->list + (&arg0->f18)[arg0->idx * 2] * 4));
}
