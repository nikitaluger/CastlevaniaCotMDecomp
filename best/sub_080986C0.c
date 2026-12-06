s32 spawnSceneObjectTableEntries(void *arg0);

void sub_080986C0(void *arg0)
{
    u8 __repair_narrow_0;
    u8 *self;
    s8 *p35;
    s8 *p29;
    s32 a;
    s32 b;
    s32 d;
    u32 changed;
    u8 *p27;
    u8 *p28;
    s32 t;
    u8 idx;
    u32 off;

    self = (u8 *)arg0;
    p35 = (s8 *)(self + 0x35);
    p29 = (s8 *)(self + 0x29);
    a = *p35;
    b = *p29;
    d = a ^ b;
    changed = (u32)((0 - d) | d) >> 0x1F;
    p27 = self + 0x27;
    if (*p27 == 2 || (p28 = self + 0x28, t = *p28 - 1, *p28 = (u8)t, (u8)t != 0)) {
        if (changed != 0) {
            spawnSceneObjectTableEntries(arg0);
        }
    } else {
        idx = self[0x26];
        off = idx << 4;
        off += (u32)*(s32 *)(self + 0x20);
        if (*(u8 *)off == 0xFF) {
            if (*p27 == 0) {
                if (changed != 0) {
                    spawnSceneObjectTableEntries(arg0);
                }
                *p27 = 2;
                return;
            }
            __repair_narrow_0 = (u8) t;
            self[0x25] = __repair_narrow_0;
        } else {
            self[0x25] = idx;
        }
        *p28 = (u8)spawnSceneObjectTableEntries(arg0);
    }
}
