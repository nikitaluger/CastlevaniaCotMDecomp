void copyBytes(void *, const void *, s32);
void resetMapRender(void);
void setLayerTilemap(s32, s32);
void setMapLayerParams(u8, s32, s32);
void setScreenTransition(s32);
void sub_0805FEC8(u16);

extern const u8 D_080DBE20[];
extern const u16 D_080CFEBC[];
extern const u16 D_080CE388[];

/* Set up a message-window scene: reset the script engine, load tileset 0x89,
 * select the window layer (2 or 3) for the given scene type, then run the
 * script id chosen by the index from that type's script table. */
/**
 * Starts a message-window scene: resets the script engine and map renderer, loads the message tileset
 * (0x89), selects the window layer for the scene type, then runs the script entry chosen by index from
 * that scene type's script table.
 */
void startMessageScene(u8 sceneType, u8 scriptIndex) {
    u8 windowLayer[4];
    u8 scene;
    u8 script;

    scene = sceneType;
    script = scriptIndex;
    copyBytes(windowLayer, D_080DBE20, 2);
    resetMapRender();
    setLayerTilemap(0, 0x89);
    setMapLayerParams(windowLayer[scene], 1, 1);
    setScreenTransition(0);
    if (scene != 0) {
        sub_0805FEC8(D_080CFEBC[script]);
    } else {
        sub_0805FEC8(D_080CE388[script * 2]);
    }
}
