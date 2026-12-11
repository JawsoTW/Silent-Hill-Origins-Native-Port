// 0x24D880 StreamSkip24D880(stream, offset) (RenderWare RwStreamSkip): offset 0 = nothing to do. By stream->type (+0):
// memory (3) moves the position (+0xC) on, past the size (+0x10) = clamps it there and reports error 5 (end of
// stream); file (1, 2) seeks the handle (+0xC) forward (0x273388 fseek(file, offset, SEEK_CUR)), and on failure
// reports error 5 only when 0x273460 (feof) says so; custom (4) calls its skip function (+0x18) with its data (+0x1C);
// any other type (0 too) reports error 0xE. Errors go through 0x24A120 / 0x24A068. Returns stream, or NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24D880, StreamSkip24D880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream64 = reg64(ctx, 4), offset64 = reg64(ctx, 5);
    const uint32_t stream = static_cast<uint32_t>(stream64), offset = static_cast<uint32_t>(offset64);
    const auto report = [&](uint32_t code) {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (offset64 == 0)
        return ret(ctx, stream);
    const uint32_t type = g.ld32(stream);
    setReg(ctx, 3, type);
    switch (type)
    {
    case 3:
    {
        const uint32_t size = g.ld32(stream + 0x10u), position = g.ld32(stream + 0xCu) + offset;
        if (size < position)
        {
            g.st32(stream + 0xCu, size);
            return report(5);
        }
        g.st32(stream + 0xCu, position);
        return ret(ctx, stream);
    }
    case 1: case 2:
    {
        const uint32_t file = g.ld32(stream + 0xCu);
        if (call(rdram, ctx, runtime, 0x273388u, {file, offset, 1u}) == 0)
            return ret(ctx, stream);
        if (call(rdram, ctx, runtime, 0x273460u, {file}) == 0)
            return ret(ctx, 0);
        return report(5);
    }
    case 4:
    {
        setReg64(ctx, 5, offset64);
        call(rdram, ctx, runtime, g.ld32(stream + 0x18u), {g.ld32(stream + 0x1Cu)});
        return ret(ctx, reg64(ctx, 2) == 0 ? 0u : stream);
    }
    case 0:
        setReg64(ctx, 5, offset64 << 32); // the game's delay slot: dsll32 a1 before the branch
        return report(0xE);
    default:
        return report(0xE);
    }
}
