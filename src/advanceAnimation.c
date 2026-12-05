struct AnimState {
    u8 flags;       /* bit 0: loop; bit 2: finished (stopped) */
    u8 index;       /* current frame index in the frame table */
    u16 duration;   /* current frame duration (16.16); 0x8000 bit = end marker */
    s32 timer;      /* 16.16 timer, increased by delta each call */
};

struct AnimFrame {
    u16 duration;   /* frame duration (16.16) */
    u16 frame;      /* frame number written to the entity */
};

/* Offset of the current-frame word (u16) inside an entity. */
#define ENTITY_ANIM_FRAME_OFFSET 0x28

/* AnimState flag bits. */
#define ANIM_FLAG_LOOP   1
#define ANIM_FLAG_FINISH 2

/* Advance an animation by delta ticks, advancing frames while the timer passes
 * each frame's duration, looping or stopping at the end marker, and writing
 * the current frame number to the entity. */
void advanceAnimation(void *entity, struct AnimState *anim, struct AnimFrame *frameTable, s32 delta) {
    struct AnimFrame *frame;
    if (anim->flags & ANIM_FLAG_FINISH)
        return;
    anim->timer += delta;
    while (1) {
        s32 durationFixed = (s32)anim->duration << 16;
        if (delta > 0) {
            s32 timer = anim->timer;
            if (timer > durationFixed) {
                frame = &frameTable[anim->index];
                if (!(frame->duration & 0x8000)) {
                    anim->duration = frame->duration;
                    anim->timer = timer - durationFixed;
                    anim->index++;
                    *(u16 *)((u8 *)entity + ENTITY_ANIM_FRAME_OFFSET) = frame->frame;
                    continue;
                }
                if (anim->flags & ANIM_FLAG_LOOP) {
                    anim->index = 0;
                    continue;
                }
                anim->flags |= ANIM_FLAG_FINISH;
                return;
            }
        }
        if (delta < 0) {
            s32 timer = anim->timer;
            if (timer < 0) {
                frame = &frameTable[anim->index];
                if (!(frame->duration & 0x8000)) {
                    anim->duration = frame->duration;
                    anim->timer = timer + ((s32)anim->duration << 16);
                    if (anim->index != 0) {
                        anim->index--;
                    } else {
                        anim->index = 0;
                        while (!(frameTable[anim->index].duration & 0x8000))
                            anim->index++;
                    }
                    *(u16 *)((u8 *)entity + ENTITY_ANIM_FRAME_OFFSET) = frame->frame;
                    continue;
                }
                if (anim->flags & ANIM_FLAG_LOOP) {
                    anim->index--;
                    continue;
                }
                anim->flags |= ANIM_FLAG_FINISH;
                return;
            }
        }
        return;
    }
}
