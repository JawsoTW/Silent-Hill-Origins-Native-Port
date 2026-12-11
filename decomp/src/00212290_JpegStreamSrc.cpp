// 0x212290 JpegStreamSrc(cinfo, stream): libjpeg's jpeg_stdio_src for this game's streams: on first use allocates
// the source manager (0x28 bytes) and its 0x1000-byte buffer (+0x20) with cinfo->mem->alloc_small (cinfo+4, method
// +0; pool 0 = JPOOL_PERMANENT), then sets the stream (+0x1C), the methods (+8 init_source 0x212350, +0xC
// fill_input_buffer 0x212360, +0x10 skip_input_data 0x212420, +0x14 resync_to_restart 0x20A1D8 (jpeg_resync_to_restart),
// +0x18 term_source 0x212568) and an empty buffer (+0 next_input_byte, +4 bytes_in_buffer = 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212290, JpegStreamSrc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), stream = arg(ctx, 1);
    if (g.ld32(cinfo + 0x18u) == 0)
    {
        const uint32_t src = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 0u, 0x28u});
        g.st32(cinfo + 0x18u, src);
        g.st32(src + 0x20u, call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 0u, 0x1000u}));
    }
    const uint32_t src = g.ld32(cinfo + 0x18u);
    g.st32(src + 0x1Cu, stream);
    g.st32(src + 0x8u, 0x212350u);
    g.st32(src + 0xCu, 0x212360u);
    g.st32(src + 0x10u, 0x212420u);
    g.st32(src + 0x14u, 0x20A1D8u);
    g.st32(src + 0x18u, 0x212568u);
    g.st32(src + 0x0u, 0);
    g.st32(src + 0x4u, 0);
    ret(ctx, 0x212350u);
}
