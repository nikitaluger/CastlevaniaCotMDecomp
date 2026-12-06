struct PlaybackState {
    s32 entry;
    s32 timer;
    s32 started;
};

struct FrameEntry {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
};

extern u8 D_02025358[];
extern u8 *D_0866F824[];
extern u8 gMainWorkspace[];

void sub_0808B470(struct PlaybackState *arg0) {
    u8 *demo = D_02025358;
    struct FrameEntry *entry = (struct FrameEntry *)(D_0866F824[(demo[0xC] & 0xF) - 1] + arg0->entry * 4);
    u8 *ws;
    if (arg0->started == 0) {
        arg0->timer = entry->h2;
        arg0->started = 1;
    }
    ws = gMainWorkspace;
    *(u16 *)(ws + 0x34) = entry->h0;
    arg0->timer -= 1;
    if (arg0->timer == 0) {
        arg0->entry += 1;
        arg0->timer = entry->h6;
        if (arg0->timer == 0) {
            *(s32 *)(ws + 0xC) = 1;
        }
    }
}
