// 0x1DFC88 ReadNodeList_1DFC88(stream, list): reads list's nodes (count +4, array +0x10, 0x18 bytes each) from a
// stream. For each node: its parent index (RwStreamReadInt32) and five reals, read into a stack record in the order
// +4, +0x14, +8, +0xC, +0x10. The node gets the parent's address (array + 0x18 * index, or 0 for index -1), the
// real +4 and the 16 bytes at +8. Stops at the first failed read and returns 0; otherwise returns list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFC88, ReadNodeList_1DFC88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0xA0}, {18, 0x90}, {21, 0x60}, {22, 0x50}, {16, 0xB0}, {19, 0x80}, {23, 0x40}, {30, 0x30}, {20, 0x70}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t stream = reg64(ctx, 4), list = reg64(ctx, 5);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return reg64(ctx, 2); };
    setReg64(ctx, 17, stream);
    setReg(ctx, 18, 0u);
    setReg64(ctx, 21, list);
    setReg(ctx, 22, 1u);
    const uint32_t count = g.ld32(static_cast<uint32_t>(list) + 4u);
    const uint32_t nodes = g.ld32(static_cast<uint32_t>(list) + 0x10u);
    setReg(ctx, 20, count);
    setReg(ctx, 19, nodes);
    bool ok = true;
    if (static_cast<int32_t>(count) > 0)
    {
        setReg(ctx, 30, 0x18u);
        setReg(ctx, 23, 0xFFFFFFFFu);
        uint32_t node = nodes;
        setReg(ctx, 16, node);
        for (uint32_t i = 0;;)
        {
            // the parent index, then five reals
            static const struct { uint32_t fn, at; } reads[] = {{0x249EF8u, 0x0u}, {0x249EA8u, 0x4u}, {0x249EA8u, 0x14u}, {0x249EA8u, 0x8u}, {0x249EA8u, 0xCu}, {0x249EA8u, 0x10u}};
            for (const auto &r : reads)
            {
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, sp + r.at);
                setReg(ctx, 6, 4u);
                if (callAt(r.fn) == 0) // RwStreamReadInt32 / RwStreamReadReal(stream, sp + at, 4)
                {
                    if (r.at == 0x10u)
                        setReg(ctx, 2, g.ld32(sp)); // (the last test's delay slot; a0 stays as the callee left it)
                    else
                        setReg64(ctx, 4, stream);
                    ok = false;
                    break;
                }
            }
            if (!ok)
                break;
            const uint32_t parent = g.ld32(sp);
            setReg(ctx, 2, parent);
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(parent)) * 0x18;
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            setReg(ctx, 3, static_cast<uint32_t>(product));
            if (parent == 0xFFFFFFFFu)
                g.st32(node, 0u);
            else
            {
                setReg(ctx, 2, static_cast<uint32_t>(product) + nodes);
                g.st32(node, static_cast<uint32_t>(product) + nodes);
            }
            ctx->f[0] = g.ldf(sp + 4u);
            ++i;
            setReg(ctx, 18, i);
            setReg(ctx, 2, static_cast<int32_t>(i) < static_cast<int32_t>(count) ? 1u : 0u);
            g.stf(node + 4u, ctx->f[0]);
            const uint64_t first = g.ldu64(sp + 8u), second = g.ldu64(sp + 0x10u);
            setReg64(ctx, 4, first);
            setReg64(ctx, 5, second);
            g.stu64(node + 8u, first);
            g.stu64(node + 0x10u, second);
            node += 0x18u;
            setReg(ctx, 16, node);
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(count))
                break;
        }
    }
    setReg64(ctx, 2, ok ? list : 0u);
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20u)), 8);
    retVoid(ctx);
}
