extern s16 D_020279E8;

/**
 * Maps the current state value (D_020279E8) to a compact index from 0 to 8, returning -1 for values
 * that have no index.
 */
s32 getStateIndex(void) {
    s32 stateValue = D_020279E8;
    if ((u32)stateValue > 14) return -1;
    switch (stateValue) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 4:
    case 5: return 3;
    case 6: return 4;
    case 10: return 5;
    case 12: return 6;
    case 13: return 7;
    case 14: return 8;
    default: return -1;
    }
}
