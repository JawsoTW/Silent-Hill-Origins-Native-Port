// 0x207408 JpegReadHeader(cinfo, require_image): libjpeg's jpeg_read_header: only in global_state (+0x14) 200 or
// 201 (else JERR_BAD_STATE 0x14 with the state, error_exit); runs jpeg_consume_input (0x2075F0). JPEG_REACHED_EOI
// (2) without an image is an error when one is required (JERR_NO_IMAGE 0x33) and aborts (0x21C068 jpeg_abort).
// Returns the consume_input result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207408, JpegReadHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), requireImage = arg(ctx, 1);
    const uint32_t state = g.ld32(cinfo + 0x14u);
    if (state - 200u >= 2u)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x14u); // msg_code = JERR_BAD_STATE
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x18u, g.ld32(cinfo + 0x14u)); // msg_parm.i[0]
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x2075F0u, {cinfo});
    if (result == 2)
    {
        if (requireImage != 0)
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x33u); // msg_code = JERR_NO_IMAGE
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
        }
        call(rdram, ctx, runtime, 0x21C068u, {cinfo});
    }
    ret(ctx, result);
}
