void markObjectRemoved(void *arg0) {
    if (arg0 != 0) {
        *(s8 *)((char *)arg0 + 0x7C) = 1;
    }
}
