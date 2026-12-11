// 0x2081E0 ConsumeMarkers(cinfo): libjpeg's consume_markers (input controller +0x1B4: {+0x10 has multiple scans,
// +0x14 end of image reached, +0x18 in headers}). After the end of the image: 2. Otherwise the marker reader
// (+0x1B8's +4 callback) runs. At a start of scan (1): the first one finishes the header setup (0x207A88,
// initial_setup) and leaves header mode; a later one without multiple scans is an error (code 0x23), then the input
// pass starts (0x207F80). At the end of the image (2): marked reached; in header mode a frame without a scan (marker
// +0x10 saw SOF) is an error (code 0x3B); otherwise the output scan number (+0x98) is kept at most the input one
// (+0x90). Returns what the reader returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2081E0, ConsumeMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const auto error = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        const uint32_t fn = g.ld32(g.ld32(cinfo));
        setReg(ctx, 3, fn);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, fn, {cinfo});
    };

    const uint32_t input = g.ld32(cinfo + 0x1B4u);
    if (g.ld32(input + 0x14u) != 0)
        return ret(ctx, 2);
    const uint32_t marker = g.ld32(cinfo + 0x1B8u);
    const uint32_t read = g.ld32(marker + 4u);
    setReg(ctx, 3, marker);
    const uint32_t result = call(rdram, ctx, runtime, read, {cinfo});
    if (result == 1)
    {
        if (g.ld32(input + 0x18u) != 0)
        {
            call(rdram, ctx, runtime, 0x207A88u, {cinfo}); // initial_setup
            g.st32(input + 0x18u, 0);
        }
        else
        {
            if (g.ld32(input + 0x10u) == 0)
                error(0x23u);
            call(rdram, ctx, runtime, 0x207F80u, {cinfo}); // start_input_pass
        }
    }
    else if (result == 2)
    {
        g.st32(input + 0x14u, 1);
        if (g.ld32(input + 0x18u) != 0)
        {
            if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0x10u) != 0)
                error(0x3Bu);
        }
        else
        {
            const int32_t inScan = static_cast<int32_t>(g.ld32(cinfo + 0x90u));
            if (inScan < static_cast<int32_t>(g.ld32(cinfo + 0x98u)))
                g.st32(cinfo + 0x98u, static_cast<uint32_t>(inScan));
        }
    }
    ret(ctx, result);
}
