// 0x185580 CloneStringRep(rep): a new copy of a string's rep {length, capacity, refs, -, text at +0x10}. The
// capacity is the smallest power of two from 16 that holds length + 1. A block of capacity + 0x10 bytes over 0x80
// comes from Malloc (0x3151C8); when that fails, the out-of-memory handler at [0x33828C] runs and Malloc is tried
// again, or with no handler the message (0x681878 / 0x6985A0) goes out, the program exits (0x1F6980) and whatever
// that returns is called. Smaller blocks come from the free lists at 0x338290 (one per 8 bytes), refilled with 20
// blocks from the chunk allocator (0x1095F0, which may give fewer) when empty. The new rep has the capacity,
// refs 1, the text copied (MemCopy 0x1D7F70, when not empty) and the length. Returns its text.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185580, CloneStringRep, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rep = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t count = frame.at(0);
    const int saves[9][2] = {{17, 0x80}, {18, 0x70}, {16, 0x90}, {19, 0x60}, {20, 0x50},
                             {21, 0x40}, {22, 0x30}, {23, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    constexpr uint32_t kMalloc = 0x3151C8u, kOomHandler = 0x33828Cu, kFreeLists = 0x338290u;

    const uint32_t need = g.ld32(rep) + 1u;
    uint32_t capacity = 16;
    while (capacity < need)
        capacity <<= 1;
    const uint32_t bytes = capacity + 0x10u;
    uint32_t block;
    if (bytes > 0x80u) // from Malloc, retrying through the out-of-memory handler
    {
        setReg(ctx, 4, bytes);
        block = callAt(kMalloc);
        while (block == 0)
        {
            uint32_t handler = g.ld32(kOomHandler);
            setReg(ctx, 4, 0x681878u);
            if (handler == 0)
            {
                setReg(ctx, 5, 0x6985A0u);
                const uint32_t out = callAt(0x299248u); // OstreamPutCString
                setReg(ctx, 4, out);
                callAt(0x299850u);
                setReg(ctx, 4, 1u);
                handler = callAt(0x1F6980u); // Run1F6858Then1F63A0 (exit)
            }
            call(rdram, ctx, runtime, handler, {});
            setReg(ctx, 4, bytes);
            block = callAt(kMalloc);
        }
    }
    else // from a free list
    {
        const uint32_t size = (capacity + 0x17u) & ~7u;
        const uint32_t list = kFreeLists + ((size >> 3) - 1u) * 4u;
        block = g.ld32(list);
        if (block != 0)
            g.st32(list, g.ld32(block));
        else // refill: the first block is ours, the rest are linked into the list
        {
            g.st32(count, 20u);
            setReg(ctx, 4, size);
            setReg(ctx, 5, count);
            const uint32_t chunk = callAt(0x1095F0u);
            const uint32_t got = g.ld32(count);
            if (got != 1u)
            {
                uint32_t at = chunk + size;
                g.st32(list, at);
                for (uint32_t k = 1; k != got - 1u; ++k, at += size)
                    g.st32(at, at + size);
                g.st32(at, 0u);
            }
            block = chunk;
        }
    }

    g.st32(block + 4u, capacity);
    g.st32(block + 8u, 1u);
    g.st32(block + 0xCu, 0u);
    const uint32_t text = block + 0x10u;
    if (g.ld32(rep) != 0)
    {
        setReg(ctx, 4, text);
        setReg(ctx, 5, rep + 0x10u);
        setReg(ctx, 6, g.ld32(rep));
        callAt(0x1D7F70u); // MemCopy1D7F70
    }
    g.st32(block, g.ld32(rep));
    finish(text);
}
