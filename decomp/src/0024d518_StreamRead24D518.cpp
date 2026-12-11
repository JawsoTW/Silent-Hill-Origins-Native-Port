// 0x24D518 StreamRead24D518(stream, buffer, size) (RwStreamRead): reads up to size bytes by stream type (+0): a
// file (1 / 2) through fread (0x2732E8(buffer, 1, size, handle +0xC)), a short read reporting error 5 at end of file
// (0x273460) or 0x8000001A otherwise; memory (3) copies from its block (+0x14) at the position (+0xC), never past
// the size (+0x10; a short one reports error 5) and moves the position on; custom (4) calls its read (+0x10, with
// +0x1C). Gives the bytes read; another type reports error 0xE and gives 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24D518, StreamRead24D518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0);
    const uint64_t buffer = reg64(ctx, 5), size = reg64(ctx, 6); // the game keeps and passes the whole registers
    auto report = [&](uint32_t code)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    const uint32_t type = g.ld32(stream);
    if (type == 1 || type == 2)
    {
        const uint32_t handle = g.ld32(stream + 0xCu);
        setReg64(ctx, 4, buffer);
        setReg(ctx, 5, 1);
        setReg64(ctx, 6, size);
        setReg(ctx, 7, handle);
        call(rdram, ctx, runtime, 0x2732E8u, {});
        const uint64_t read = reg64(ctx, 2);
        if (read == size)
            return retVoid(ctx);
        report(call(rdram, ctx, runtime, 0x273460u, {handle}) != 0 ? 5u : 0x8000001Au);
        setReg64(ctx, 2, read);
        return retVoid(ctx);
    }
    if (type == 3)
    {
        const uint32_t position = g.ld32(stream + 0xCu);
        const uint64_t left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(stream + 0x10u) - position)));
        uint64_t count = size;
        if (left < size)
        {
            count = left;
            report(5);
        }
        setReg64(ctx, 4, buffer);
        setReg(ctx, 5, g.ld32(stream + 0x14u) + g.ld32(stream + 0xCu));
        setReg64(ctx, 6, count);
        call(rdram, ctx, runtime, 0x1D7F70u, {});
        g.st32(stream + 0xCu, g.ld32(stream + 0xCu) + static_cast<uint32_t>(count));
        setReg64(ctx, 2, count);
        return retVoid(ctx);
    }
    if (type == 4)
    {
        setReg(ctx, 4, g.ld32(stream + 0x1Cu));
        setReg64(ctx, 5, buffer);
        setReg64(ctx, 6, size);
        call(rdram, ctx, runtime, g.ld32(stream + 0x10u), {});
        return retVoid(ctx);
    }
    report(0xEu);
    return ret(ctx, 0);
}
