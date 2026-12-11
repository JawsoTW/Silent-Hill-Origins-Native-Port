// 0x20A558 JpegReadRestartMarker(cinfo): libjpeg's read_restart_marker: gets the next marker (0x209AD0 =
// next_marker) unless one is waiting (unread_marker, +0x1A0); when it is the expected RSTn (0xD0 +
// marker->next_restart_num, cinfo->marker at +0x1B8, +0x14) it is traced (JTRC_RST 0x62, emit_message level 3) and
// used up, otherwise src->resync_to_restart (cinfo->src at +0x18, method +0x14) decides. next_restart_num then
// steps on (mod 8). Returns 1, or 0 when it must be suspended.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20A558, JpegReadRestartMarker, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    if (g.ld32(cinfo + 0x1A0u) == 0 && call(rdram, ctx, runtime, 0x209AD0u, {}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t restartNum = g.ld32(g.ld32(cinfo + 0x1B8u) + 0x14u);
    if (g.ld32(cinfo + 0x1A0u) == 0xD0u + restartNum)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x62u); // msg_code = JTRC_RST
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(g.ld32(cinfo + 0x1B8u) + 0x14u)); // msg_parm.i[0]
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0x4u), {cinfo, 3u, g.ld32(cinfo)}); // emit_message (a2 = err)
        g.st32(cinfo + 0x1A0u, 0);
    }
    else if (call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x18u) + 0x14u), {cinfo, restartNum}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t marker = g.ld32(cinfo + 0x1B8u);
    g.st32(marker + 0x14u, (g.ld32(marker + 0x14u) + 1u) & 7u);
    ret(ctx, 1);
}
