// 0x267848 AddUniqueEntry267848(list, entry): appends a copy of a 20-byte entry (its +0..+0xC, +0x10 cleared) to a
// list (+0 data, +4 count, +8 capacity, +0xC sorted), doubling the capacity with the engine's realloc (hint
// 0x1040131, the result not checked) when it is full, and re-sorts it (0x2676E0) when the list keeps itself sorted.
// An entry with the same id (+8) already there reports error 2 (plugin 0x131) and gives NULL; otherwise the list.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

namespace
{
uint32_t multLo(R5900Context* ctx, uint32_t a, uint32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<uint32_t>(product);
}
} // namespace

PS2X_DECOMP(0x267848, AddUniqueEntry267848, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t list = arg(ctx, 0), entry = arg(ctx, 1);
    const uint32_t count = g.ld32(list + 4u);
    if (count != 0)
    {
        const uint32_t data = g.ld32(list), id = g.ld32(entry + 8u);
        setReg(ctx, 7, count); // a3 / a2 as the search leaves them for the calls after it
        if (g.ld32(data + 8u) != id)
            setReg(ctx, 6, id);
        for (uint32_t i = 0; i < count; ++i)
        {
            if (g.ld32(data + 20u * i + 8u) != id)
                continue;
            const uint32_t error = frame.at(0);
            g.st32(error, 0x131u);
            setReg(ctx, 2, 0x131u);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {2u}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    const uint32_t used = g.ld32(list + 4u);
    if (used == g.ld32(list + 8u))
    {
        const uint32_t capacity = used << 1;
        const uint32_t bytes = multLo(ctx, capacity, 20u);
        g.st32(list + 8u, capacity);
        g.st32(list, call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {g.ld32(list), bytes, 0x1040131u}));
    }
    const uint32_t index = g.ld32(list + 4u);
    const uint32_t offset = multLo(ctx, index, 20u);
    g.st32(list + 4u, index + 1u);
    const uint32_t slot = g.ld32(list) + offset;
    g.st32(slot + 8u, g.ld32(entry + 8u));
    g.st32(slot + 0xCu, g.ld32(entry + 0xCu));
    g.st32(slot, g.ld32(entry));
    const uint32_t word4 = g.ld32(entry + 4u);
    g.st32(slot + 0x10u, 0);
    g.st32(slot + 4u, word4);
    if (g.ld32(list + 0xCu) != 0)
        call(rdram, ctx, runtime, 0x2676E0u, {slot, list});
    return ret(ctx, list);
}
