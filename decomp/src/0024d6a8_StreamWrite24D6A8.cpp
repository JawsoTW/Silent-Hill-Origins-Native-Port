// 0x24D6A8 StreamWrite24D6A8(stream, buffer, size) (RenderWare RwStreamWrite): writes size bytes by stream type
// (+0): a file (1 / 2) through fwrite (0x273338(buffer, 1, size, handle +0xC)), a short write reporting error
// 0x8000001C; memory (3) appends at the position (+0xC) of its block (+0x14, made with malloc(0x200) when there is
// none, error 0x80000013 with 0x200), growing it with realloc (by the size when that is over 0x1FF, else by 0x200;
// error 0x80000013 with the growth) when the size (+0x10) left is too small; custom (4) calls its write (+0x14,
// with +0x1C), whose 0 gives 0. Any other type reports error 0xE. Returns the stream, or 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24D6A8, StreamWrite24D6A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), buffer = arg(ctx, 1), size = arg(ctx, 2);
    const uint32_t error = frame.at(0);
    auto fail = [&](uint32_t code, bool withArg, uint32_t a1) // {1, _rwerror(code, ...)} then RwErrorSet; gives 0
    {
        g.st32(error, 1);
        const uint32_t e = withArg ? call(rdram, ctx, runtime, 0x24A120u, {code, a1}) : call(rdram, ctx, runtime, 0x24A120u, {code});
        g.st32(error + 4u, e);
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };

    const uint32_t type = g.ld32(stream);
    if (type == 3)
    {
        const uint32_t memory = stream + 0xCu; // {position, size, block}
        uint32_t capacity;
        if (g.ld32(memory + 8u) == 0)
        {
            const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {0x200, 0x30404u});
            g.st32(memory + 8u, block);
            if (block == 0)
                return fail(0x80000013u, true, 0x200);
            g.st32(memory + 4u, 0x200);
        }
        capacity = g.ld32(memory + 4u);
        if (capacity - g.ld32(memory) < size)
        {
            const uint32_t grown = size > 0x1FFu ? size + capacity : capacity + 0x200u;
            const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {g.ld32(memory + 8u), grown, 0x1030404u});
            if (block == 0)
                return fail(0x80000013u, true, grown - g.ld32(memory + 4u));
            g.st32(memory + 8u, block);
            g.st32(memory + 4u, grown);
        }
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(memory + 8u) + g.ld32(memory), buffer, size});
        g.st32(memory, g.ld32(memory) + size);
        return ret(ctx, stream);
    }
    if (type == 1 || type == 2)
    {
        if (call(rdram, ctx, runtime, 0x273338u, {buffer, 1, size, g.ld32(stream + 0xCu)}) == size)
            return ret(ctx, stream);
        return fail(0x8000001Cu, false, 0);
    }
    if (type == 4)
    {
        const uint32_t write = g.ld32(stream + 0x14u);
        return ret(ctx, call(rdram, ctx, runtime, write, {g.ld32(stream + 0x1Cu), buffer, size}) != 0 ? stream : 0u);
    }
    return fail(0xE, false, 0);
}
