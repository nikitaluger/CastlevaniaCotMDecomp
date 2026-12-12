extern void MP2K_voice_reset(void *);
extern void sub_080C1510();
extern void sub_080C1280(u8 *, u8 *);
extern void sub_080C0E7C(u32, u32, u32, u32);
extern void sub_080C0E00(u32, u32, u32);

void MP2K_event_nxx(u32 idx, u8 * song_in, u8 * trk_in)
{
    u8 * song;
    u8 * trk;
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
    u32 c_1;
    u32 c_2;
    u32 c_b5;
    u32 *temp;
    song = song_in;
    trk = trk_in;

    temp = *(u32 **)0x03007FF0;
    state = temp;
    trk[4] = *(u8 *)(0x0810ACC8 + idx);
    notes = *(u8 **)(trk + 0x40);
    { u32 compared = notes[0]; if (compared < 0x80) {
        trk[5] = compared;
        /*__repair_loop_weight*/do { notes++; } while (0);
        { u32 compared_ = notes[0]; if (compared_ < 0x80) {
            s32 temp2;
            trk[6] = compared_;
            do { notes++; } while (0);
            temp2 = notes[0];
            if (temp2 < 0x80) {
                { __typeof__(trk[4]) t0 = trk[4], t1 = notes[0]; trk[4] = t0 + t1; }
                do { notes++; } while (0);
            }
        } }
        *(u8 **)(trk + 0x40) = notes;
    } }
    c_1 = trk[0x24];
    if ((c_1 & 0xC0) != 0) {
        if ((c_1 & 0x40) != 0) {
            cnt = trk[5];
            v = ((u8 *)(trk + 0x2C))[cnt];
        } else {
            v = trk[5];
        }
        entry = (u8 *)(*(u32 *)(trk + 0x28) + v * 12);
        if ((entry[0] & 0xC0) != 0) {
            return;
        }
        if ((c_1 & 0x80) != 0) {
            if ((entry[3] & 0x80) != 0) {
                trk[21] = (u8)((entry[3] - 0xC0) << 1);
                trk[0] = trk[0] | 3;
            }
            prio = entry[1];
            do { v = (u32)prio; } while (0);
        } else {
            prio = trk[5];
            do { v = (u32)prio; } while (0);
        }
    } else {
        entry = (u8 *)(trk + 0x24);
        prio = trk[5];
        do { v = (u32)prio; } while (0);
    }
    c = (song[9]) + ((u32)trk[29]);
    if (c > 255) {
        do { c = 255; } while (0);
    }
    k = entry[0] & 7;
    best = 0;
    if (k != 0) {
        rec = *(u8 **)((u8 *)state + 0x1C);
        if (rec == 0) {
            return;
        }
        rec += (k - 1) << 6;
        c_2 = rec[0];
        if ((c_2 & 0xC7) == 0) {
            goto found;
        }
        if ((c_2 & 0x40) != 0) {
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
    p = (u8 *)trk;
    cnt = c;
    k = 0;
    best = 0;
    rec = (u8 *)((u8 *)state + 0x50);
    do { c = 0; } while (0);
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
        do { c = c + 1; } while (0);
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
        do { do { do { sub_080C1510(trk); } while (0); } while (0); } while (0);
    }
    do { do { do { sub_080C1280(song, trk); } while (0); } while (0); } while (0);
    *(u32 *)(rec + 0x10) = *(u32 *)(trk + 4);
    rec[19] = (u8)v;
    rec[8] = (u8)prio;
    rec[1] = entry[0];
    *(u32 *)(rec + 0x24) = *(u32 *)(entry + 4);
    *(u32 *)(rec + 4) = *(u32 *)(entry + 8);
    *(u16 *)(rec + 12) = *(u16 *)(trk + 30);
    c_b5 = rec[0x12];
    rec[2] = (u8)((trk[0x10] * c_b5) >> 7);
    rec[3] = (u8)((trk[0x11] * c_b5) >> 7);
    k = (u32)rec[8] + (u32)(s8)trk[8];
    if ((s32)k < 0) {
        k = 0;
    }
    if (prio != 0) {
        rec[30] = entry[2];
        v = entry[3];
        if ((v & 0x80) != 0) {
            rec[31] = (u8)v;
        } else if ((v & 0x70) == 0) {
            rec[31] = 8;
        } else {
            rec[31] = (u8)v;
        }
        do { do { do { do { do { sub_080C0E7C(prio, k, trk[9], *(u32 *)((u8 *)state + 0x30)); } while (0); } while (0); } while (0); } while (0); } while (0);
    } else {
        do { do { sub_080C0E00(p, k, trk[9]); } while (0); } while (0);
    }
    *(u32 *)(rec + 0x20) = (u32)v;
    rec[0] = 0x80;
    trk[0] = trk[0] & 0xF0;
}
