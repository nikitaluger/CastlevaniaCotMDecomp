
extern u16 D_020279E8;

/**
 * Maps the current game state value (D_020279E8) to a small group index from 0 to 4, returning -1 for
 * states that have no group. It is a sibling of getStateIndex, which maps the same state to a
 * different index set.
 */
s32 getStateGroupIndex(void)
{
    s16 stateOffset = (s16)D_020279E8 - 3;
    switch (stateOffset) {
    case 0:
        return 0;
    case 4:
        return 1;
    case 1:
    case 2:
        return 2;
    case 6:
        return 3;
    case 12:
        return 4;
    default:
        return -1;
    }
}
