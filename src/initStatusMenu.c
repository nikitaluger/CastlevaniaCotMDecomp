extern u8 gGameStatus[];
extern void *gMenuState[];
void *createChildObject(void *, s32);
void sub_0800F4D4(s32, u8, s32);
void sub_0800F584(u8, u8);
void sub_0806D930(void *);
void copyBytes(void *, void *, s32);

/* Create two status objects, copy their base stats from the shared work state,
 * then load their graphics. */
/**
 * Initialise the status screen: create its two child objects, copy the base stats from the game-status
 * block, recompute the derived stats, clamp the two selected indices to at least one, and load their
 * graphics.
 */
void initStatusMenu(void *parent)
{
    u8 *gameStatus = gGameStatus;
    u32 objectIndex = 0;
    u8 *menuState = (u8 *)gMenuState;
    void **objectSlot;
    void *child;
    u8 *menu;
    u8 *indexA;
    u8 selectedIndex;
    u32 statOffset;

    objectSlot = (void **)(menuState + 0x48);

    do {
        child = createChildObject(parent, 0x1B);
        *objectSlot = child;
        *(u8 *)((u8 *)child + 0x3C) = 5;
        child = *objectSlot++;
        *(u8 *)((u8 *)child + 0x44) = (u8)objectIndex;
        objectIndex++;
    } while (objectIndex <= 1);

    menu = (u8 *)gMenuState;
    statOffset = 0xB1;
    statOffset <<= 2;
    copyBytes(menu, gameStatus + statOffset, 0x48);
    sub_0806D930(menu);
    indexA = menu;
    indexA += 0x40;
    if (*indexA == 0) *indexA = 1;
    menu += 0x41;
    if (*menu == 0) *menu = 1;
    selectedIndex = *menu;
    sub_0800F4D4(0, selectedIndex, 0x82 << 2);
    selectedIndex = *indexA;
    sub_0800F4D4(1, selectedIndex, 0x80 << 2);
    sub_0800F584(*menu, *indexA);
}
