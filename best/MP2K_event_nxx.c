extern void MP2K_voice_reset(void *);
extern void sub_080C1510(u8 *, u8 *);
extern void sub_080C1280(u8 *, u8 *);
extern void sub_080C0E7C(u32, u32, u32, u32);
extern void sub_080C0E00(u32, u32, u32);

void MP2K_event_nxx(u32 idx, u8 *song, u8 *trk)
{
    u32 *state;
    u8 *notes;
    u8 *entry;
    u8 *rec;
    u8 *best;
    u8 *p;
    u32 prio;
    u32 cnt;
    u32 k;
    u32 v;
    u32 c;

    state = *(u32 **)0x03007FF0;
    trk[4] = *(u8 *)(0x0810ACC8 + idx);
    notes = *(u8 **)(trk + 0x40);
    if (notes[0] < 0x80) {
        trk[5] = notes[0];
        notes++;
        if (notes[0] < 0x80) {
            trk[6] = notes[0];
            notes++;
            if (notes[0] < 0x80) {
                trk[4] = trk[4] + notes[0];
                notes++;
            }
        }
        *(u8 **)(trk + 0x40) = notes;
    }
    c = trk[0x24];
    if ((c & 0xC0) != 0) {
        if ((c & 0x40) != 0) {
            v = ((u8 *)(trk + 0x2C))[trk[5]];
        } else {
            v = trk[5];
        }
        entry = (u8 *)(*(u32 *)(trk + 0x28) + v * 12);
        if ((entry[0] & 0xC0) != 0) {
            return;
        }
        if ((c & 0x80) != 0) {
            if ((entry[3] & 0x80) != 0) {
                trk[21] = (u8)((entry[3] - 0xC0) << 1);
                trk[0] = trk[0] | 3;
            }
            prio = entry[1];
        } else {
            prio = trk[5];
        }
    } else {
        entry = (u8 *)(trk + 0x24);
        prio = trk[5];
    }
    v = (u32)prio;
    c = (u32)trk[29] + song[9];
    if (c > 255) {
        c = 255;
    }
    k = entry[0] & 7;
    best = 0;
    if (k != 0) {
        rec = *(u8 **)((u8 *)state + 0x1C);
        if (rec == 0) {
            return;
        }
        rec += (k - 1) << 6;
        c = rec[0];
        if ((c & 0xC7) == 0) {
            goto found;
        }
        if ((c & 0x40) != 0) {
            goto found;
        }
        if (rec[19] < v) {
            goto found;
        }
        if (rec[19] != v) {
            return;
        }
        if (*(u32 *)(rec + 0x2C) >= (u32)trk) {
            goto found;
        }
        return;
    }
    cnt = c;
    p = (u8 *)trk;
    k = 0;
    best = 0;
    rec = (u8 *)((u8 *)state + 0x50);
    c = 0;
    do {
        if ((rec[0] & 0xC7) == 0) {
            goto found;
        }
        if ((rec[0] & 0x40) != 0) {
            if (k != 0) {
                goto cmp2;
            }
            k = 1;
            cnt = rec[19];
            p = *(u8 **)(rec + 0x2C);
        } else {
            if (k != 0) {
                goto next;
            }
        cmp2:
            if (rec[19] < cnt) {
                cnt = rec[19];
                p = *(u8 **)(rec + 0x2C);
            } else if (rec[19] > cnt) {
                goto next;
            } else {
                if (*(u32 *)(rec + 0x2C) > (u32)p) {
                    p = *(u8 **)(rec + 0x2C);
                } else if (*(u32 *)(rec + 0x2C) < (u32)p) {
                    goto next;
                }
            }
        }
        best = rec;
    next:
        rec += 0x40;
        c = c + 1;
    } while (c < v);
    rec = best;
    if (rec == 0) {
        return;
    }
found:
    MP2K_voice_reset(rec);
    *(u32 *)(rec + 0x30) = 0;
    *(u32 *)(rec + 0x34) = *(u32 *)(trk + 0x20);
    if (*(u32 *)(trk + 0x20) != 0) {
        *(u32 *)(*(u32 *)(trk + 0x20) + 0x30) = (u32)rec;
    }
    *(u32 *)(trk + 0x20) = (u32)rec;
    *(u32 *)(rec + 0x2C) = (u32)trk;
    trk[28] = trk[27];
    if (trk[28] != 0) {
        sub_080C1510(trk, trk);
    }
    sub_080C1280(song, trk);
    *(u32 *)(rec + 0x10) = *(u32 *)(trk + 4);
    rec[19] = (u8)v;
    rec[8] = (u8)prio;
    rec[1] = entry[0];
    *(u32 *)(rec + 0x24) = *(u32 *)(entry + 4);
    *(u32 *)(rec + 4) = *(u32 *)(entry + 8);
    *(u16 *)(rec + 12) = *(u16 *)(trk + 30);
    c = rec[0x12];
    rec[2] = (u8)((trk[0x10] * c) >> 7);
    rec[3] = (u8)((trk[0x11] * c) >> 7);
    k = (u32)rec[8] + (u32)(s8)trk[8];
    if ((s32)k < 0) {
        k = 0;
    }
    if (prio != 0) {
        rec[30] = entry[2];
        v = entry[3];
        if ((v & 0x80) != 0 || (v & 0x70) != 0) {
            rec[31] = (u8)v;
        } else {
            rec[31] = 8;
        }
        sub_080C0E7C(prio, k, trk[9], *(u32 *)((u8 *)state + 0x30));
    } else {
        sub_080C0E00(p, k, trk[9]);
    }
    *(u32 *)(rec + 0x20) = (u32)v;
    rec[0] = 0x80;
    trk[0] = trk[0] & 0xF0;
}
