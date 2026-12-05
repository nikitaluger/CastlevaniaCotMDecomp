void copyPoseAttrs(void *dst, void *src);

/* Advance one step of a paired-pose sequence. When the gate flags are set,
 * the command at the current step picks one of four attribute settings for
 * the target part; otherwise the target copies the source part's attribute
 * word. The pose value is always copied from the source part, both render
 * layers of the paired actor are cleared, then - when the source part's step
 * is 0x1A/0x1E/0x22 - its matching attribute record is copied onto both
 * layers, the target part advances to the next step and both layers activate. */
void updatePairedPoseStep(struct PairedPoseEntity *entity) {
    u8 *self;
    struct PairedPosePart *target;
    u8 *paired;
    u8 *layerBPtr;
    struct PairedPosePart *sourcePart;
    u16 nextState;

    self = (u8 *)entity;
    target = *(struct PairedPosePart **)(self + 0x38);
    do { paired = *(u8 **)(self + 0x3C); } while (0);
    do { do { do { layerBPtr = paired + 0x48; } while (0); } while (0); } while (0);

    if (self[0x84] != 0 && self[0x80] != 0) {
        s32 stepIndex;
        s32 cmd;
        stepIndex = *(s16 *)(self + 0x22);
        do { cmd = *(u8 *)(self + stepIndex * 2 + 0x19); } while (0);
        switch (cmd & 3) {
        case 0:
            *(u16 *)target = (*(u16 *)target & 0x0FFF) | POSE_ATTR_0;
            break;
        case 1:
            *(u16 *)target = (*(u16 *)target & 0x0FFF) | POSE_ATTR_1;
            break;
        case 2:
            *(u16 *)target = (*(u16 *)target & 0x0FFF) | POSE_ATTR_2;
            break;
        case 3:
            *(u16 *)target = (*(u16 *)target & 0x0FFF) | POSE_ATTR_3;
            break;
        }
    } else {
        sourcePart = *(struct PairedPosePart **)(*(u8 **)(self + 0x28) + 0x38);
        *(u16 *)target = *(u16 *)sourcePart;
    }

    sourcePart = *(struct PairedPosePart * volatile *)(self + 0x28);
    sourcePart = *(struct PairedPosePart * volatile *)&sourcePart->next;
    {
        u16 pose;
        s32 active;
        pose = sourcePart->pose;
        active = 0;
        target->pose = pose;
        target->flags &= 0xBF;
        *(u8 *)(*(u8 **)(paired + 0x28) + 1) = active;
        *(u8 *)(*(u8 **)(layerBPtr) + 1) = active;
    }

    nextState = *(s16 *)(*(u8 **)(*(u8 **)(self + 0x28) + 0x38) + 0x28);
    switch (nextState) {
    case POSE_STEP_0x1A: {
        u8 *pose;
        copyPoseAttrs(*(void **)(paired + 0x28), (pose = POSE_RECORD_0x1A));
        copyPoseAttrs(*(void **)(layerBPtr), pose + 8);
        nextState = POSE_NEXT_STEP_0x1A;
        break;
    }
    case POSE_STEP_0x1E: {
        u8 *pose;
        copyPoseAttrs(*(void **)(paired + 0x28), (pose = POSE_RECORD_0x1E));
        copyPoseAttrs(*(void **)(layerBPtr), pose + 8);
        nextState = POSE_NEXT_STEP_0x1E;
        break;
    }
    case POSE_STEP_0x22: {
        u8 *pose;
        copyPoseAttrs(*(void **)(paired + 0x28), (pose = POSE_RECORD_0x22));
        copyPoseAttrs(*(void **)(layerBPtr), pose + 8);
        nextState = POSE_NEXT_STEP_0x22;
        break;
    }
    default:
        return;
    }
    target->step = nextState;
    target->flags |= 0x40;
    *(u8 *)(*(u8 **)(paired + 0x28) + 1) = 1;
    *(u8 *)(*(u8 **)(layerBPtr) + 1) = 1;
}
