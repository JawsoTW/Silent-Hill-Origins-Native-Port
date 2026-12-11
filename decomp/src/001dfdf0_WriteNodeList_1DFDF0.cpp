// 0x1DFDF0 WriteNodeList_1DFDF0(list, stream): writes list's nodes (count +4, array +0x10, 0x18 bytes each) to a
// stream, the reverse of ReadNodeList_1DFC88: each node's parent becomes an index ((parent - array) / 0x18 through
// the multiply by 0xAAAAAAAB and a shift by 3, or -1 for none), copied with the node's real +4 and its 16 bytes at
// +8 to a stack record, then written as RwStreamWriteInt32(index) and five reals (StreamWriteViaBuffer) in the order
// +4, +0x14, +8, +0xC, +0x10. Stops at the first failed write and returns 0; otherwise returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFDF0, WriteNodeList_1DFDF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0xB0}, {19, 0x80}, {23, 0x40}, {17, 0xA0}, {18, 0x90}, {20, 0x70}, {22, 0x50}, {30, 0x30}, {21, 0x60}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint32_t list = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 16, stream);
    setReg(ctx, 19, 0u);
    setReg(ctx, 23, 1u);
    const uint32_t count = g.ld32(list + 4u);
    const uint32_t nodes = g.ld32(list + 0x10u);
    setReg(ctx, 21, count);
    setReg(ctx, 22, nodes);
    uint32_t result = 1;
    if (static_cast<int32_t>(count) > 0)
    {
        setReg(ctx, 20, 0xAAAAAAABu);
        setReg(ctx, 30, 0xFFFFFFFFu);
        uint32_t node = nodes;
        setReg(ctx, 17, node);
        for (uint32_t i = 0;;)
        {
            const uint32_t parent = g.ld32(node);
            const uint32_t delta = parent - nodes;
            setReg(ctx, 2, delta);
            if (parent == 0)
                g.st32(sp, 0xFFFFFFFFu);
            else
            {
                const int64_t product = static_cast<int64_t>(static_cast<int32_t>(delta)) * static_cast<int32_t>(0xAAAAAAABu);
                ctx->lo = sext(static_cast<uint32_t>(product));
                ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
                const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(product)) >> 3);
                setReg(ctx, 2, index);
                g.st32(sp, index);
            }
            ctx->f[0] = g.ldf(node + 4u);
            setReg(ctx, 18, sp + 8u);
            g.stf(sp + 4u, ctx->f[0]);
            const uint64_t first = g.ldu64(node + 8u), second = g.ldu64(node + 0x10u);
            setReg64(ctx, 2, first);
            setReg64(ctx, 3, second);
            g.stu64(sp + 8u, first);
            g.stu64(sp + 0x10u, second);
            static const struct { uint32_t fn, at; } writes[] = {{0x249E08u, 0x0u}, {0x249D70u, 0x4u}, {0x249D70u, 0x14u}, {0x249D70u, 0x8u}, {0x249D70u, 0xCu}, {0x249D70u, 0x10u}};
            bool ok = true;
            for (const auto &w : writes)
            {
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, sp + w.at);
                setReg(ctx, 6, 4u);
                if (callAt(w.fn) == 0) // RwStreamWriteInt32 / StreamWriteViaBuffer(stream, sp + at, 4)
                {
                    if (w.at == 0x14u)
                        setReg(ctx, 5, sp + 8u);
                    else if (w.at == 0x10u)
                        ++i, setReg(ctx, 19, i);
                    else
                        setReg64(ctx, 4, stream);
                    ok = false;
                    break;
                }
            }
            if (!ok)
            {
                result = 0;
                break;
            }
            ++i;
            setReg(ctx, 19, i);
            setReg(ctx, 2, static_cast<int32_t>(i) < static_cast<int32_t>(count) ? 1u : 0u);
            node += 0x18u;
            setReg(ctx, 17, node);
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(count))
                break;
        }
    }
    setReg(ctx, 2, result);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20u)), 8);
    retVoid(ctx);
}
