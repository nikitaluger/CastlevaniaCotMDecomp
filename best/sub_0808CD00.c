extern void sub_08005E80(u16 snd);
extern void sub_0808D05C(s32 a, s32 b);
extern void sub_08005FC4(s32 a, s32 b, s32 c, s32 d, void *e);
static inline short __repair_store_halfword(int x){x=(unsigned int)x<<16;x=(int)x>>16;return x;}


void sub_0808CD00(u8 *obj)
{
    u16 __repair_narrow_0;
    u8 *blk;
    u16 *st;
    u8 *gs;
    u8 *ws;
    u16 v;
    u16 v_1_;
    u16 v_1;
    u16 tA;
    s32 n_0xFFFB;
    s32 n_0xFFFD;

    do {
    blk = *(u8 **)(obj + 0x6C);
    st = (u16 *)(blk + 4);
    gs = (u8 *)0x02025358;
    } while (0);
    if (st[0] != 0)
        goto tail;
    ws = (u8 *)0x02025FF0;
    v = *(u16 *)(ws + 0x14D8);
    if (v == 0)
        goto tail;
    if (*(u8 *)(gs + 0x0C) != 0)
        goto tail;
    st[0] = v;
    *(u16 *)(ws + 0x14D8) = 0;
    switch (st[0]) {
    case 0xFFF4:
        tA = *(u16 *)(ws + 0x14DA);
        st[1] = tA;
        if (tA != 0)
            sub_08005E80(st[1]);
        sub_0808D05C(st[1], 0x100);
        st[0] = 0;
        break;
    case 0xFFF5:
        sub_08005FC4(0, st[1], 4, 0, (void *)0x080C0385);
        st[1] = 0;
        st[0] = 0;
        break;
    case 0xFFF6:
        st[0] = 0;
        st[1] = 0;
        sub_08005FC4(0, st[1], 12, 0, (void *)0x080C0385);
        break;
    case 0xFFF7:
        sub_08005FC4(0, st[1], 20, 0, (void *)0x080C0385);
        st[1] = 0;
        st[0] = 0;
        break;
    case 0xFFF8:
        st[2] = *(u16 *)(ws + 0x14DA);
        *(s32 *)((u8 *)st + 8) = 0x82;
        sub_08005FC4(0, st[1], 8, 0, (void *)0x080C0385);
        break;
    case 0xFFF9:
        st[2] = *(u16 *)(ws + 0x14DA);
        *(s32 *)((u8 *)st + 8) = 0xC2;
        sub_08005FC4(0, st[1], 12, 0, (void *)0x080C0385);
        break;
    case 0xFFFA:
        st[2] = *(u16 *)(ws + 0x14DA);
        *(s32 *)((u8 *)st + 8) = 0x3D;
        break;
    case 0xFFFB:
        *(s32 *)((u8 *)st + 8) = 7;
        break;
    case 0xFFFC:
        v = *(u16 *)(ws + 0x14DA);
        if (st[1] == v) {
            st[0] = 0;
        } else {
            st[2] = v;
            *(s32 *)((u8 *)st + 8) = 0x12;
            sub_08005FC4(0, st[1], 1, 0, (void *)0x080C0385);
        }
        break;
    case 0xFFFD:
        v = *(u16 *)(ws + 0x14DA);
        if (st[1] != v) {
            st[2] = v;
            *(s32 *)((u8 *)st + 8) = 0x12;
        } else {
            *(u16 *)(ws + 0x14DE) = 0x100;
            *(u16 *)(ws + 0x14E0) = 1;
            st[0] = 0;
        }
        break;
    case 0xFFFE:
        *(u16 *)(ws + 0x14DE) = 0;
        *(u16 *)(ws + 0x14E0) = 1;
        break;
    case 0xFFFF:
        __repair_narrow_0 = (u16) (*(u16 *)(ws + 0x14DA));
        *(u16 *)(ws + 0x14DE) = __repair_narrow_0;
        *(u16 *)(ws + 0x14E0) = 1;
        st[0] = 0;
        break;
case 0xfff3: break; }

tail:
    switch (st[0]) {
    case 0xFFF8:
    case 0xFFF9:
    case 0xFFFA:
    case 0xFFFC:
    case 0xFFFD:
        n_0xFFFD = *(s32 *)((u8 *)st + 8) - 1;
        *(s32 *)((u8 *)st + 8) = n_0xFFFD;
        if (n_0xFFFD == 0) {
            tA = st[2];
            st[1] = tA;
            if (tA != 0)
                sub_08005E80(st[1]);
            sub_0808D05C(st[1], 0x100);
            st[0] = 0;
        }
        break;
    case 0xFFFB:
        n_0xFFFB = *(s32 *)((u8 *)st + 8) - 1;
        *(s32 *)((u8 *)st + 8) = n_0xFFFB;
        if (n_0xFFFB == 0) {
            sub_08005FC4(0, st[1], 4, 0, (void *)0x080C0385);
            st[0] = 0;
        }
        break;
    case 0xFFFE:
        if (*(s16 *)(ws + 0x14DC) == 0) {
            st[0] = 0;
            st[1] = 0;
        }
        break;
    }

    if (*(s16 *)(ws + 0x14DC) > *(s16 *)(ws + 0x14DE)) {
        v_1_ = (*(u16 *)(ws + 0x14DC)) - *(u16 *)(ws + 0x14E0);
        *(u16 *)(ws + 0x14DC) = v_1_;
        do { if ((s16)v_1_ < *(s16 *)(ws + 0x14DE))
            *(u16 *)(ws + 0x14DC) = *(u16 *)(ws + 0x14DE); } while (0);
        sub_08005FC4(1, st[1], -1, (s16)*(u16 *)(ws + 0x14DC), (void *)0x080C129D);
    }
    if (*(s16 *)(ws + 0x14DC) < *(s16 *)(ws + 0x14DE)) {
        v_1 = (*(u16 *)(ws + 0x14DC)) + *(u16 *)(ws + 0x14E0);
        *(u16 *)(ws + 0x14DC) = __repair_store_halfword(v_1);
        if ((s16)v_1 > *(s16 *)(ws + 0x14DE))
            *(u16 *)(ws + 0x14DC) = *(u16 *)(ws + 0x14DE);
        sub_08005FC4(1, st[1], -1, (s16)*(u16 *)(ws + 0x14DC), (void *)0x080C129D);
    }
}
