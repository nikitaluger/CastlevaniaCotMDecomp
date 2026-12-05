void copyPoseAttrs(void *dst, void *src);

typedef struct Rec_sub_0803A820_source {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x34];
    void * m38;
} Rec_sub_0803A820_source;
typedef struct Rec_sub_0803A820_sprite {
    u8 pad0[0x2];
    u16 m2;
    u8 pad4[0x24];
    u16 m28;
    u8 m2A;
} Rec_sub_0803A820_sprite;
/* Advance one step of the paired pose animation: apply the step command's
 * sprite-attribute flags, mirror the linked actor's pose block onto the
 * sprite, and copy this pose's attributes onto both render parts. */
void updatePoseState(void *actor) {
    u8 *self;
    struct PoseSprite *sprite;
    u8 *workBlock;
    u8 *partB;
    struct PoseActor *other;
    struct PoseSprite *workState;
    u16 poseState;
    u16 attr1Val;

    u32 zero;
    self = (u8 *)actor;
    sprite = *(struct PoseSprite **)(self + POSE_ACTOR_SPRITE);
    do { workBlock = *(u8 **)(self + POSE_ACTOR_WORK); } while (0);
    do { do { do { partB = workBlock + POSE_WORK_PART_B; } while (0); } while (0); } while (0);
    zero = 0;

    if (*(u32 *)(self + POSE_ACTOR_ACTIVE) != 0 && self[POSE_ACTOR_BYTE] != 0) {
        s32 stepIndex;
        s32 cmd;
        stepIndex = *(s16 *)(self + POSE_ACTOR_STEP);
        do { cmd = *(u8 *)(self + stepIndex * 2 + POSE_ACTOR_STREAM); } while (0);
        switch (cmd & 3) {
        case 0:
            *(u16 *)sprite = (*(u16 *)sprite & 0x0FFF) | 0xD000;
            break;
        case 1:
            *(u16 *)sprite = (*(u16 *)sprite & 0x0FFF) | 0xE000;
            break;
        case 2:
            *(u16 *)sprite = (*(u16 *)sprite & 0x0FFF) | 0xC000;
            break;
        case 3:
            *(u16 *)sprite = (*(u16 *)sprite & 0x0FFF) | 0xF000;
            break;
        }
    } else {
        workState = *(struct PoseSprite **)(*(u8 **)(self + POSE_ACTOR_LINK) + POSE_ACTOR_SPRITE);
        *(u16 *)sprite = *(u16 *)workState;
    }

    other = *(struct PoseActor * volatile *)(self + POSE_ACTOR_LINK);
    workState = (*(struct PoseSprite * volatile *) &other->poseBlock);
    attr1Val = workState->attr1;
    zero = 0;
    sprite->attr1 = attr1Val;
    sprite->flags &= 0xBF;
    *(u8 *)(*(u8 **)(workBlock + POSE_WORK_PART_A) + 1) = zero;
    *(u8 *)(*(u8 **)(partB) + 1) = zero;

    poseState = *(s16 *)(*(u8 **)(*(u8 **)(self + POSE_ACTOR_LINK) + POSE_ACTOR_SPRITE) + POSE_SPRITE_STATE);
    switch (poseState) {
    case 0x1A: {
        u8 *pose;
        copyPoseAttrs(*(void **)(workBlock + POSE_WORK_PART_A), (pose = POSE_TABLE_0x1A));
        copyPoseAttrs(*(void **)(partB), pose + 8);
        poseState = 0x26;
        break;
    }
    case 0x1E: {
        u8 *pose;
        copyPoseAttrs(*(void **)(workBlock + POSE_WORK_PART_A), (pose = POSE_TABLE_0x1E));
        copyPoseAttrs(*(void **)(partB), pose + 8);
        poseState = 0x27;
        break;
    }
    case 0x22: {
        u8 *pose;
        copyPoseAttrs(*(void **)(workBlock + POSE_WORK_PART_A), (pose = POSE_TABLE_0x22));
        copyPoseAttrs(*(void **)(partB), pose + 8);
        poseState = 0x28;
        break;
    }
    default:
        return;
    }
    sprite->state = poseState;
    sprite->flags |= 0x40;
    *(u8 *)(*(u8 **)(workBlock + POSE_WORK_PART_A) + 1) = 1;
    *(u8 *)(*(u8 **)(partB) + 1) = 1;
}
