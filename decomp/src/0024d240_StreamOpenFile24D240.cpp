// 0x24D240 StreamOpenFile24D240(stream, mode, name) (RenderWare file stream open): modes 1 / 2 / 3 open name with
// the mode strings at 0x6B35C0 / 0x6B35C8 / 0x6B35D0 (0x2731A0); another mode reports error 0xD. A file goes in
// +0xC and the stream is returned; otherwise error 0x80000002 (with the name) is reported and NULL returned.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24D240, StreamOpenFile24D240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), mode = arg(ctx, 1), name = arg(ctx, 2), error = frame.at(0);
    const auto report = [&](uint32_t code, std::initializer_list<uint32_t> args) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        (void)code;
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, args));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    uint32_t file = 0;
    if (mode >= 1u && mode <= 3u)
    {
        static const uint32_t kModes[] = {0x6B35C0u, 0x6B35C8u, 0x6B35D0u};
        file = call(rdram, ctx, runtime, 0x2731A0u, {name, kModes[mode - 1u]});
    }
    else
    {
        setReg(ctx, 4, 0xD);
        report(0xD, {0xD});
    }
    if (file != 0)
    {
        g.st32(stream + 0xCu, file);
        return ret(ctx, stream);
    }
    report(0x80000002u, {0x80000002u, name});
    return ret(ctx, 0);
}
