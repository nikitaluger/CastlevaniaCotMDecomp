/* Second attempt: drop the redundant & 0xFF mask.  ld_r3_tp_adr_i ends in a plain
 * `ldrb r3,[r2,#0]`, so the value is already zero-extended and the ROM has no mask
 * instruction; this matches the arithmetic exactly and removes one operation. */
extern u32 ld_r3_tp_adr_i(u8 *ctx);

void sub_080BFC84(u8 *o, u8 *ctx)
{
    u32 v;

    v = ld_r3_tp_adr_i(ctx) << 1;
    *(u16 *)(o + 0x1C) = (u16)v;
    *(u16 *)(o + 0x20) = (u16)((v * *(u16 *)(o + 0x1E)) >> 8);
}

