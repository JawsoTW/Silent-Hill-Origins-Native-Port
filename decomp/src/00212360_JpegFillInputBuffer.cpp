// 0x212360 JpegFillInputBuffer(cinfo): libjpeg's fill_input_buffer for this game's stream source (cinfo->src at
// +0x18: +0 next_input_byte, +4 bytes_in_buffer, +0x1C stream, +0x20 buffer, +0x24 start_of_file): reads up to
// 0x1000 bytes with 0x24D518(stream, buffer, 0x1000). On 0 bytes: an empty file is an error (JERR_INPUT_EMPTY
// 0x2A, error_exit), otherwise a warning (JWRN_JPEG_EOF 0x78, emit_message(-1)) and a fake EOI marker (FF D9,
// 2 bytes) is put in. Then the buffer is current and start_of_file is cleared. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212360, JpegFillInputBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t bytes = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(src + 0x1Cu), g.ld32(src + 0x20u), 0x1000u});
    if (bytes == 0)
    {
        if (g.ld32(src + 0x24u) != 0) // start of file: nothing at all
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x2Au); // msg_code = JERR_INPUT_EMPTY
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0x0u), {cinfo, err, 0u}); // error_exit
        }
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x78u); // msg_code = JWRN_JPEG_EOF
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0x4u), {cinfo, 0xFFFFFFFFu, err}); // emit_message(-1)
        g.st8(g.ld32(src + 0x20u), 0xFF); // insert a fake EOI marker
        g.st8(g.ld32(src + 0x20u) + 1u, 0xD9);
        bytes = 2;
    }
    const uint32_t buffer = g.ld32(src + 0x20u);
    g.st32(src + 0x4u, bytes);
    g.st32(src + 0x0u, buffer);
    g.st32(src + 0x24u, 0);
    ret(ctx, 1);
}
