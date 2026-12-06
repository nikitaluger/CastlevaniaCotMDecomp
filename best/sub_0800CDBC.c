extern void sub_080C31E0(void *, void *);
extern void sub_080C31E4(void *, void *, void *);

void sub_0800CDBC(void *arg0)
{
    u8 *self;
    u8 *cam;
    u8 *table;
    u8 *menu;
    u8 *idxp;
    u32 mask;
    u32 idx;
    u16 v;
    u32 off;
    u8 *base;
    u8 step;
    void **callbacks;
    void **scriptCallbacks;

    self = (u8 *)arg0;
    cam = (u8 *)0x02021E90;
    mask = 0xDFFF;
    *(u16 *)(cam + (0x93 << 5)) = *(u16 *)(cam + (0x93 << 5)) & mask;
    table = (u8 *)0x080CAFA8;
    menu = (u8 *)0x020278D0;
    idxp = menu + 0x64;
    idx = *idxp * 4;
    v = (*(u8 *)(table + idx + 1) << 8) | (*(u8 *)(table + idx) << 2);
    *(u16 *)(cam + 0x1262) = v;
    if (*(u8 *)(table + idx + 2) == 0xFF) {
        *(u16 *)(cam + (0x95 << 5)) = *(u16 *)(cam + (0x95 << 5)) | (0x80 << 6);
    } else {
        *(u16 *)(cam + (0x95 << 5)) = *(u16 *)(cam + (0x95 << 5)) & mask;
        idx = *idxp * 4;
        v = (*(u8 *)(table + idx + 3) << 8) | (*(u8 *)(table + idx) << 2);
        *(u16 *)(cam + 0x12A2) = v;
    }
    *(u8 *)(menu + 0x67) = 0;
    off = (*(s16 *)(self + 0x22)) * 2;
    *(u8 *)(self + off + 0x19) = 0;
    base = self + 0x18;
    scriptCallbacks = (void **)0x08671BB0;
    sub_080C31E4(base, self + 0x22, *scriptCallbacks);
    off = (*(s16 *)(self + 0x22)) * 2;
    *(u8 *)(self + off + 0x19) = *(u8 *)(self + off + 0x19) + 1;
    off = (*(s16 *)(self + 0x22)) * 2;
    step = *(base + off);
    callbacks = *(void **)(self + 0x14);
    sub_080C31E0(self, callbacks[step]);
}
