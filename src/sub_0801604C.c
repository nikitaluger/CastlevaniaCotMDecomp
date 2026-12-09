typedef struct {
    u16 w0;
    u8 pad[2];
    u32 m4;
    u32 m8;
    u32 mC;
    u32 m10;
} Rec_dst;

typedef struct {
    u8 pad0[2];
    u16 flags;
    u32 m4;
    u32 m8;
    u32 mC;
    u32 m10;
    u32 m14;
    u32 m18;
    Rec_dst *dst;
} Rec_obj;

void sub_0801604C(Rec_obj *obj)
{
    u16 v;

    obj->dst->w0 = obj->flags;
    v = obj->flags;

    if ((v & 0xF0) != 0) {
        if ((v & 0x60) != 0) {
            obj->dst->m4 = obj->mC - (obj->m4 + obj->m14);
            obj->dst->m8 = 0;
        } else {
            obj->dst->m4 = 0;
            obj->dst->m8 = obj->m10 - (obj->m8 + obj->m18);
        }
    } else {
        obj->dst->m4 = obj->mC - (obj->m4 + obj->m14);
        obj->dst->m8 = obj->m10 - (obj->m8 + obj->m18);
    }
    obj->dst->m10 = 0;
    obj->dst->mC = 0;
}
