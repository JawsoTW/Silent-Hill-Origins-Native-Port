// 0x1E3880 ReadTable_1E3880(stream): reads (0x249EF8(stream, buf, bytes)) a count n, allocates n words through the
// allocator table (*0x24CB50())(n, 0), and fills it: header {n, kind}, n words of data, then n - 1 more blocks of
// {count, kind} plus count words, read with 0x249EF8 for kind 0, 0x249EA8 for kind 1 and skipped for other kinds
// (which then take no room). Returns the table, or 0 when a read or the allocation fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3880, ReadTable_1E3880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    Frame f(ctx, 0x90);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t count = f.at(0), kind = f.at(4u);
    auto read = [&](uint32_t to, uint32_t bytes)
    {
        return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, bytes}) != 0;
    };
    if (!read(count, 4u))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t alloc = g.ld32(call(rdram, ctx, runtime, 0x24CB50u, {}));
    const uint32_t table = call(rdram, ctx, runtime, alloc, {g.ld32(count), 0});
    if (table == 0)
    {
        setReg(ctx, 4, stream);
        ret(ctx, 0);
        return;
    }
    if (!read(count, 4u))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(table, g.ld32(count));
    if (!read(kind, 4u))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(table + 4u, g.ld32(kind));
    if (!read(table + 8u, g.ld32(count) << 2))
    {
        ret(ctx, 0);
        return;
    }
    const int32_t blocks = static_cast<int32_t>(g.ld32(count));
    uint32_t at = table + 8u + (static_cast<uint32_t>(blocks) << 2);
    for (int32_t i = 1; i < blocks; ++i)
    {
        if (!read(count, 4u))
        {
            setReg(ctx, 4, stream);
            ret(ctx, 0);
            return;
        }
        if (!read(kind, 4u))
        {
            ret(ctx, 0);
            return;
        }
        g.st32(at, g.ld32(count));
        g.st32(at + 4u, g.ld32(kind));
        at += 8u;
        const uint32_t type = g.ld32(kind);
        const int32_t n = static_cast<int32_t>(g.ld32(count));
        if (type != 0 && type != 1)
        {
            setReg(ctx, 6, static_cast<uint32_t>(n));
            setReg(ctx, 4, stream);
            continue;
        }
        setReg(ctx, 6, static_cast<uint32_t>(n) << 2);
        if (n > 0 && call(rdram, ctx, runtime, type == 0 ? 0x249EF8u : 0x249EA8u, {stream, at, static_cast<uint32_t>(n) << 2}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        at += g.ld32(count) << 2;
        setReg(ctx, 4, stream);
    }
    ret(ctx, table);
}
