typedef struct { u32 w[10]; } Copy10;
extern Copy10 D_081001CC;
extern u32 D_081001F4;
extern u8 D_08453FA0[];
extern void *copyBytes(void *, void *, u32);
extern void *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern void _call_via_r1(void *, void *);

void sub_0808D88C(u8 *obj)
{
    Copy10 tmp;
    u8 buf[6];
    void *fx;
    s32 mode;
s32 __repair_phase_mode;
    u32 v;
u32 __repair_phase_v_1;
u32 __repair_phase_v_2;

    tmp = D_081001CC;
    copyBytes(buf, &D_081001F4, 6);
    fx = allocSpriteObject();
    if (fx != 0) {
        *(void **)(obj + 0x38) = fx;
        __repair_phase_mode = *(u8 *)(obj + 0x74);
        if (__repair_phase_mode == 0) mode = 0;
        else if (__repair_phase_mode == 1) mode = 8;
        else if (__repair_phase_mode == 2) mode = 0x10;
        else if (__repair_phase_mode == 3) mode = 0x18;
        else mode = 0x20;
        allocWorkSlot(obj, 0, mode, 0);
        __repair_phase_v_1 = *(u32 *)(obj + 0x3c);
        if (__repair_phase_v_1 == 0) {
            _call_via_r1(obj, *(void **)(obj + 0x24));
            return;
        }
        {
            u8 *counter = (u8 *)0x02027898;
            u32 *tabA = (u32 *)0x02021E90;
            s32 k = (*counter + 1) << 6;
            v = *(u32 *)((u8 *)tabA + 0x1278 + k);
            *(u32 *)((u8 *)fx + 0x14) = *(u32 *)(obj + 0x4c) - ((v + 0x800000) & 0xFFFF0000);
            __repair_phase_v_2 = *(u32 *)((u8 *)tabA + 0x127C + ((*counter + 1) << 6));
            *(u32 *)((u8 *)fx + 0x18) = *(u32 *)(obj + 0x5c) - ((__repair_phase_v_2 - 0x8000) & 0xFFFF0000);
            *(u32 *)((u8 *)fx + 0x1c) = 0x80000001;
            *(u32 *)((u8 *)fx + 0x24) = __repair_phase_v_2;
            *(u16 *)fx |= *(u16 *)0x82025FF1;
            *(obj + 0x70) = 0x1e;
        }
    } else {
        _call_via_r1(obj, *(void **)(obj + 0x24));
    }
}
