// 0x20A1D8 ResyncToRestart(cinfo, desired): libjpeg jpeg_resync_to_restart. Warns 0x79 (must resync: marker,
// desired), then decides by the unread marker (+0x1A0): below SOF0 skip it (2), not an RSTn resync here (3), the
// next RST or the one after (3), the previous two (2), else discard it (1); traces 0x61 (recovery action, level 4).
// 1 clears the unread marker and returns 1; 2 reads the next marker (NextMarker_209AD0; a suspend returns 0) and
// decides again; 3 returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20A1D8, ResyncToRestart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), desired = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {17, 0x80}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {30, 0x10}, {18, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // err->msg_code / msg_parm.i[0..1], then emit_message(cinfo, level)
    const auto message = [&](uint32_t code, uint32_t p0, uint32_t p1, uint32_t level, bool fnInV0) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, p0);
        g.st32(g.ld32(cinfo) + 0x1Cu, p1);
        const uint32_t err = g.ld32(cinfo);
        const uint32_t fn = g.ld32(err + 4u);
        setReg(ctx, fnInV0 ? 2 : 3, fn);
        setReg(ctx, fnInV0 ? 3 : 2, err);
        call(rdram, ctx, runtime, fn, {cinfo, level});
    };

    int32_t marker = static_cast<int32_t>(g.ld32(cinfo + 0x1A0u));
    message(0x79u, static_cast<uint32_t>(marker), desired, 0xFFFFFFFFu, true); // JWRN_MUST_RESYNC
    const int32_t rstNext = static_cast<int32_t>(0xD0u + ((desired + 1u) & 7u));
    const int32_t rstAfter = static_cast<int32_t>(0xD0u + ((desired + 2u) & 7u));
    const int32_t rstPrev = static_cast<int32_t>(0xD0u + ((desired - 1u) & 7u));
    const int32_t rstBefore = static_cast<int32_t>(0xD0u + ((desired - 2u) & 7u));
    for (;;)
    {
        uint32_t action;
        if (marker < 0xC0)
            action = 2;
        else if (static_cast<uint32_t>(marker - 0xD0) >= 8u)
            action = 3;
        else if (marker == rstNext || marker == rstAfter)
            action = 3;
        else if (marker == rstPrev || marker == rstBefore)
            action = 2;
        else
            action = 1;
        message(0x61u, static_cast<uint32_t>(marker), action, 4u, false); // JTRC_RECOVERY_ACTION
        if (action == 1u)
        {
            g.st32(cinfo + 0x1A0u, 0u);
            return ret(ctx, 1u);
        }
        if (action == 3u)
            return ret(ctx, 1u);
        if (call(rdram, ctx, runtime, 0x209AD0u, {cinfo}) == 0) // NextMarker_209AD0
            return ret(ctx, 0u);
        marker = static_cast<int32_t>(g.ld32(cinfo + 0x1A0u));
    }
}
