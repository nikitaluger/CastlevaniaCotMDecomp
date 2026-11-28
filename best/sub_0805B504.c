extern s32 sub_08014090(s16);
extern s32 sub_080145D8(s32, s32, s32, s32);
extern s32 sub_080144A4(s32);
extern u32 scaleByRandom(u32);
extern void *spawnBudgetedEffect(s32, s32);

void sub_0805B504(void *arg0) {
    void *r6 = *(void **)((u8 *)arg0 + 0xac);
    u8 *modePtr = (u8 *)arg0 + 0x40;
    u8 *table1 = (u8 *)0x080CFDF8;
    u8 *table2 = (u8 *)0x080CFDEC;
    void *r1p;
    s32 cx;
    s32 cy;
    s32 res;
    u32 t2;
    u32 cnt;
    u8 *gw;
    u8 *m3c;
    u32 parent;
    u32 t2b;
    
    u8 *o;
    u8 *d1;
    s32 stored1;
    s32 base1;
    s32 r0;
    s32 r0_1;
    s32 r0_2;
    u8 frame;
    s32 off;
    s32 add;
    s32 r1;
    s32 limit;
    u8 *g2;
    u8 *d2p;
    u8 *r6p;
    u8 *r5;
    u8 *r7;
    u8 *r6b;
    s32 stored2;
    s32 base2;
    s32 limit2;
    s16 t1;

    t1 = *(s16 *)(table1 + (*((u8 *)arg0 + 0x40)) * 4);
    if (sub_08014090(t1) == 0) {
        r1p = *(void **)((u8 *)r6 + 4);
        cx = *(s16 *)r1p;
        cx <<= 16;
        cy = *(s16 *)((u8 *)r1p + 2);
        cy <<= 16;
        res = sub_080145D8(cx, cy, 0x00780000, 0x00500000);
        if (res == 0) {
            *(u8 *)((u8 *)arg0 + 0x3c) = 1;
        } else {
            t2 = *(u32 *)(((u8 *)0x080CFDEC) + (*((u8 *)arg0 + 0x40)) * 4);
            cnt = sub_080144A4(t2);
            if (cnt <= 3) {
                m3c = (u8 *)arg0 + 0x3c;
                (*m3c)--;
                if (*m3c == 0) *m3c = 0x64;

                gw = (u8 *)0x02025FF0;
                parent = *(u32 *)(gw + 0x1870);
                t2b = *(u32 *)(((u8 *)0x080CFDEC) + (*((u8 *)arg0 + 0x40)) * 4);
                r1p = spawnBudgetedEffect((s32)parent, (s32)t2b);
                if (r1p != 0) {
                    o = (u8 *)r1p;
                    d1 = (u8 *)0x02023108;

                    stored1 = 0;
                    goto loop1_body;
                    loop1_header: 
                        base1 = *(s32 *)(gw + 0x174C);
                        if (stored1 <= base1 - 0x00300000) goto loop1_exit;
                    loop1_body: 
                        r0_1 = (s32)scaleByRandom(0x00C00000);
                        frame = *(gw + 0x18A8);
                        off = (frame + 1) << 6;
                        add = *(s32 *)(d1 + off);
                        r0 = r0_1 + add;
                        r1 = r0 + 0x00188000;
                        *(s32 *)(o + 0x4c) = r1;
                        stored1 = r1;
                        base1 = *(s32 *)(gw + 0x174C);
                        limit = base1 + 0x00300000;
                        if (stored1 < limit) goto loop1_header;
                    loop1_exit: ;

                    r5 = (u8 *)0x02025FF0;
                    d2p = (u8 *)0x0202310C;
                    r6p = r5 + 0x1750;
                    
                    r7 = d2p;
                    r6b = r6p;

                    stored2 = 0;
                    goto loop2_body;
                    loop2_header: 
                        base2 = *(s32 *)r6b;
                        if (stored2 <= base2 - 0x00300000) goto loop2_exit;
                    loop2_body: 
                        r0_2 = (s32)scaleByRandom(0x00800000);
                        frame = *(r5 + 0x18A8);
                        off = (frame + 1) << 6;
                        add = *(s32 *)(r7 + off);
                        r0 = r0_2 + add;
                        r1 = r0 + 0x00108000;
                        *(s32 *)(o + 0x5c) = r1;
                        stored2 = r1;
                        base2 = *(s32 *)r6b;
                        limit2 = base2 + 0x00300000;
                        if (stored2 < limit2) goto loop2_header;
                    loop2_exit: ;
                }
            }
        }
    }
}
