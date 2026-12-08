typedef struct {
    u8 pad[0x1C];
    u32 f1C;
} MainWorkspace;

extern void _call_via_r1(void *obj, int f);
extern void stepDelayTimer(void *slot, u32 v);
extern void sub_0806D588(u32 v, void *slot);

void sub_08089088(void *o)
{
    u8 *s;
    u32 *acc;
    u32 w;
    u32 v;

    s = *(u8 **)((u8 *)o + 0x6C);
    acc = (u32 *)(s + 4);
    w = *(u32 *)((u8 *)o + 0x38);
    v = *acc + acc[2];
    *acc = v;
    if ((int)v > 0x0107FFFF) {
        ((MainWorkspace *)0x02025FF0)->f1C = 2;
        _call_via_r1(o, *(int *)((u8 *)o + 0x24));
    } else {
        stepDelayTimer(s + 0x20, w);
        sub_0806D588(w, acc);
    }
}
