extern u8 gCameraState[];

/* Advances the camera scroll position each frame.
 * The camera control flags select between fast and slow scroll speeds;
 * the scroll value is accumulated, the scroll flag is cleared, and the
 * frame counter is incremented. */
s32 advanceCameraScroll(void)
{
    struct CameraState *cam = (struct CameraState *)gCameraState;

    if (cam->scrollCtrl & CAMERA_FLAG_FAST_SCROLL) {
        cam->scrollNext = cam->scrollX + CAMERA_SCROLL_SPEED_FAST;
    } else {
        cam->scrollNext = cam->scrollX + CAMERA_SCROLL_SPEED_SLOW;
    }
    cam->scrollX = cam->scrollNext;
    cam->scrollFlag = 0;
    cam->scrollFrame++;
    return 0;
}
