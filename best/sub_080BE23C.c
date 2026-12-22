typedef struct Actor Actor;

struct Actor {
    u16 f0;
    u16 f2;
    u8 pad04[0x10];
    void *f14;
    u8 pad18[0x08];
    u16 f20;
    u16 f22;
    void *f24;
    u8 pad28[0x14];
    u8 *f3C;
};

extern u8 *D_08670760[];

void sub_0800168C(void *a, s32 b, s32 c, s32 d);
void sub_080C31E0(void *a, void *b);
void sub_080C31E8(void *a);

void sub_080BE23C(Actor *arg0)
{
    u8 *src[2];
    u32 rr[2];
    u32 gg[2];
    u32 bb[2];
    u8 *obj;
    u8 **pSrc;
    u32 *pR;
    u32 *pG;
    u32 *pB;
    s32 off;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 idx;
    u16 h;
    u32 t;

    sub_0800168C(arg0, 0, 0xF8C, 0);
    obj = arg0->f3C;
    if (obj == 0) {
        sub_080C31E0(arg0, arg0->f24);
        return;
    }
    pSrc = src;
    *(s32 *)(obj + 4) = 3;
    *(s32 *)(obj + 8) = 1;
    do { i = 0; } while (0);
    pR = rr;
    pG = gg;
    if (i <= 3) {
        do { pB = bb; } while (0);
        do {
            u8 *temp;
            j = i + 1;
            if (j == 4) {
                j = 0;
            }
            do { do { do { src[0] = D_08670760[i]; } while (0); } while (0); } while (0);
            temp = D_08670760[j];
            do { do { do { off = i * 0x300; } while (0); } while (0); } while (0);
            src[1] = temp;
            for (k = 0; k <= 0x3F; k++) {
                u32 *qR;
                u32 *qG;
                qR = pR;
                qG = pG;
                for (m = 0; m <= 1; m++) {
                    h = *(u16 *)(pSrc[m] + k * 2);
                    t = h << 16;
                    *qR++ = (h & 0x1F) << 16;
                    *qG++ = ((t >> 21) & 0x1F) << 16;
                    bb[m] = ((t >> 26) & 0x1F) << 16;
                }
                do { *(u32 *)(obj + 0x38C + off + k * 12) = (rr[1] - rr[0]) >> 5;
                *(u32 *)(obj + 0x390 + off + k * 12) = (gg[1] - gg[0]) >> 5;
                *(u32 *)(obj + 0x394 + off + k * 12) = (pB[1] - pB[0]) >> 5; } while (0);
            }
            do { do { do { i++; } while (0); } while (0); } while (0);
        } while (i <= 3);
    }
    arg0->f2 = 0x800 | arg0->f2;
    arg0->f14 = (void *)0x080BE389;
    arg0->f22 = 1;
    sub_080C31E8(arg0);
}
