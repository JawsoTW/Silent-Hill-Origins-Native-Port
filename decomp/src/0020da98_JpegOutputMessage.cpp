// 0x20DA98 JpegOutputMessage(cinfo): libjpeg's output_message (method +8 of JpegStdError's manager) with the
// printing taken out: the manager's format_message (cinfo->err +0xC) writes the text into a stack buffer, and
// nothing is done with it. Leaves what format_message returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20DA98, JpegOutputMessage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0); // the message buffer at +0
    const uint32_t cinfo = arg(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 0xCu), {cinfo, frame.at(0)});
}
