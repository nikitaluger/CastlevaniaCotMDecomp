extern struct Ent *gCurrentAttacker;
extern struct Ent *gHitListHead;
extern struct Ent *gEntityListHead;

struct Ent {
    u8 flags00;          /* bit 0x40: active / collidable */
    u8 pad01;
    u8 attackCat;        /* attacker's hit-category mask */
    u8 vulnerableCat;    /* target's hit-category mask */
    u16 flags04;         /* bit 0x200: also set the secondary hit flag */
    u8 _p06[0x0A];
    void *owner;         /* source/owner; equal owners never collide */
    u16 status;          /* bit 0: hit, bit 1: secondary */
    u8 _p16[0x0A];
    struct Ent *next;
    u8 flags24;          /* bit 4: can deal a hit, bit 1: can be hit */
    u8 _p25;
    s16 radiusX;         /* half-width for the overlap test */
    s16 radiusY;         /* half-height for the overlap test */
    u8 _p2A[6];
    s16 posX;
    s16 posY;
};

/* Scan the collision list for the first entity the attacker overlaps, unlink
 * it, set its hit flags and return it; return 0 when nothing is hit. */
/* Scan the collision list for the first entity the attacker overlaps, unlink it, set its hit flags and return it; return 0 when nothing is hit. */ /* Scan the collision list for the first entity the attacker overlaps, unlink it, set its hit flags and return it; return 0 when nothing is hit. */ struct Ent *hitTestEntities(struct Ent *attacker) {
    struct Ent *target;
    struct Ent **link;
    s32 dist;
    u16 flags;

    if (!(attacker->flags24 & 4))
        return 0;
    if (!(attacker->flags00 & 0x40))
        return 0;
    if (attacker == gCurrentAttacker) {
        target = gHitListHead;
        link = &gHitListHead;
    } else {
        target = gEntityListHead;
        gCurrentAttacker = attacker;
        link = &gHitListHead;
    }
    if (target == 0)
        goto clear;
    while (1) {
        if ((attacker->attackCat & target->vulnerableCat) && (1 & target->flags24) &&
            (attacker->owner != target->owner) && (target->flags00 & 0x40)) {
            dist = target->posX - attacker->posX;
            if (dist < 0) dist = -dist;
            if (dist < (s32)(target->radiusX + attacker->radiusX)) {
                dist = target->posY - attacker->posY;
                if (dist < 0) dist = -dist;
                if (dist < (s32)(target->radiusY + attacker->radiusY)) {
                    *link = target->next;
                    flags = 1 | target->status;
                    target->status = flags;
                    if (attacker->flags04 & 0x200) target->status = flags | 2;
                    return target;
                }
            }
        }
        target = target->next;
        if (target == 0)
            goto clear;
    }

clear:
    *link = 0;
    return 0;
}
