// 0x20A378 JpegInitMarkerReader(cinfo): libjpeg's jinit_marker_reader: allocates the 0xAC-byte marker reader
// (cinfo->mem->alloc_small, cinfo+4 method +0, pool 0) as cinfo->marker (+0x1B8) with its methods (+0
// reset_marker_reader 0x20A618, +4 read_markers 0x209C68, +8 read_restart_marker 0x20A558), process_COM
// (+0x1C) and all 16 process_APPn (+0x20..) = skip_variable 0x20A440 with 0 length limits (+0x60, +0x64..),
// APP0 and APP14 = get_interesting_appn 0x2097F8; then resets it as reset_marker_reader does. Returns the reader.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20A378, JpegInitMarkerReader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    constexpr uint32_t kSkipVariable = 0x20A440u, kGetInterestingAppn = 0x2097F8u;
    const uint32_t marker = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 0u, 0xACu});
    g.st32(cinfo + 0x1B8u, marker);
    g.st32(marker + 0x0u, 0x20A618u); // reset_marker_reader
    g.st32(marker + 0x4u, 0x209C68u); // read_markers
    g.st32(marker + 0x8u, 0x20A558u); // read_restart_marker
    g.st32(marker + 0x1Cu, kSkipVariable); // process_COM
    g.st32(marker + 0x60u, 0); // length_limit_COM
    for (uint32_t i = 0; i < 16; ++i)
    {
        g.st32(marker + 0x20u + i * 4u, kSkipVariable); // process_APPn[i]
        g.st32(marker + 0x64u + i * 4u, 0); // length_limit_APPn[i]
    }
    g.st32(marker + 0x58u, kGetInterestingAppn); // APP14
    g.st32(marker + 0x20u, kGetInterestingAppn); // APP0
    // reset_marker_reader
    g.st32(cinfo + 0x1A0u, 0); // unread_marker
    const uint32_t reader = g.ld32(cinfo + 0x1B8u);
    g.st32(cinfo + 0xD8u, 0); // comp_info
    g.st32(cinfo + 0x90u, 0); // input_scan_number
    g.st32(reader + 0xA4u, 0); // cur_marker
    g.st32(reader + 0xCu, 0); // saw_SOI
    g.st32(reader + 0x10u, 0); // saw_SOF
    g.st32(reader + 0x18u, 0); // discarded_bytes
    setReg(ctx, 6, marker);
    setReg(ctx, 7, kSkipVariable);
    ret(ctx, reader);
}
