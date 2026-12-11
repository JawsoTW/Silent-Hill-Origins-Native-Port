// 0x1A8E28 ExpandPathNode_1A8E28(self, node): one step of the path search. node = {+0 key, +4 parent, +8 cost so
// far, +0xC estimate, +0x10 open, +0x14 closed}. For each of the graph's (+0x14) neighbours of node's key (virtual
// +0x28 count, +0x30 nth), skipping the parent: the cost through node is node's cost plus the edge cost (graph
// virtual +0x38); self (virtual +0x30 of the vtable at +0x50) gives the neighbour's record (none ends the step).
// A record that is open or closed with a cost no worse is left alone; otherwise it takes node as its parent, the new
// cost and an estimate (cost + SumParts_1A9368(self+0x2C, key, goal +0xC)), stops being closed, and is pushed into
// the open queue (+0x18 virtual +0x20, then open) or re-sorted there (virtual +0x28). Then node is closed (+0x14 = 1).
// Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1A8E28, ExpandPathNode_1A8E28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {16, 0x70}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t selfReg = reg64(ctx, 4), nodeReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), node = arg(ctx, 1);
    const auto finish = [&]() {
        setReg(ctx, 2, 1u);
        g.st32(node + 0x14u, 1u); // node is closed
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x20u)), 8);
        retVoid(ctx);
    };
    // obj's virtual function at `slot` of the vtable at vtableAt; the other arguments are set by the caller.
    const auto virtualCall = [&](uint32_t obj, uint32_t vtableAt, uint32_t slot) {
        const uint32_t vtable = g.ld32(vtableAt);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    setReg64(ctx, 17, selfReg);
    setReg64(ctx, 18, nodeReg);
    setReg(ctx, 19, 0u);
    const uint32_t graph = g.ld32(self + 0x14u);
    setReg(ctx, 6, graph);
    setReg(ctx, 5, g.ld32(node));
    const uint64_t count = virtualCall(graph, graph, 0x28u); // graph->virtual +0x28(key): neighbour count
    setReg64(ctx, 20, count);
    if (count == 0)
        return finish();
    for (uint64_t i = 0; i < count;)
    {
        const uint32_t graph2 = g.ld32(self + 0x14u);
        setReg(ctx, 7, graph2);
        setReg64(ctx, 6, i);
        setReg(ctx, 5, g.ld32(node));
        const uint64_t neighbourReg = virtualCall(graph2, graph2, 0x30u); // graph->virtual +0x30(key, i)
        const uint32_t neighbour = static_cast<uint32_t>(neighbourReg);
        setReg64(ctx, 16, neighbourReg);
        const uint32_t parent = g.ld32(node + 4u);
        setReg(ctx, 2, parent);
        if (parent != 0)
        {
            setReg(ctx, 2, g.ld32(parent));
            if (static_cast<uint64_t>(sext(g.ld32(parent))) == neighbourReg) // the way back
            {
                ++i;
                setReg64(ctx, 19, i);
                continue;
            }
        }
        g.st32(sp, neighbour);
        setReg64(ctx, 6, neighbourReg);
        g.st32(sp + 4u, node);
        const uint32_t graph3 = g.ld32(self + 0x14u);
        setReg(ctx, 7, graph3);
        setReg(ctx, 5, g.ld32(node));
        virtualCall(graph3, graph3, 0x38u); // graph->virtual +0x38(key, neighbour): the edge cost (f0)
        ctx->f[1] = add_s(g.ldf(node + 8u), ctx->f[0]);
        setReg64(ctx, 5, neighbourReg);
        ctx->f[2] = add_s(ctx->f[1], 0.0f);
        setReg64(ctx, 6, nodeReg);
        g.stf(sp + 8u, ctx->f[1]);
        g.stf(sp + 0xCu, ctx->f[2]);
        const uint64_t recordReg = virtualCall(self, self + 0x50u, 0x30u); // self->virtual +0x30(neighbour, node)
        const uint32_t record = static_cast<uint32_t>(recordReg);
        setReg64(ctx, 16, recordReg);
        if (recordReg == 0)
            return finish();
        // Open or closed already: only a cheaper way changes it.
        bool seen = g.ld32(record + 0x10u) != 0;
        setReg(ctx, 2, g.ld32(record + 0x10u));
        if (!seen)
        {
            seen = g.ld32(record + 0x14u) != 0;
            setReg(ctx, 2, g.ld32(record + 0x14u));
        }
        bool better = true;
        if (seen)
        {
            ctx->f[1] = g.ldf(record + 8u);
            ctx->f[0] = g.ldf(sp + 8u);
            better = !le_s(ctx->f[1], ctx->f[0]);
        }
        if (!better)
        {
            ++i;
            setReg64(ctx, 19, i);
            continue;
        }
        g.st32(record + 4u, node);
        setReg(ctx, 4, self + 0x2Cu);
        ctx->f[0] = g.ldf(sp + 8u);
        g.stf(record + 8u, ctx->f[0]);
        setReg(ctx, 5, g.ld32(sp));
        setReg(ctx, 6, g.ld32(self + 0xCu));
        call(rdram, ctx, runtime, 0x1A9368u, {}); // SumParts_1A9368(self+0x2C, neighbour, goal): the estimate (f0)
        ctx->f[1] = add_s(g.ldf(record + 8u), ctx->f[0]);
        setReg(ctx, 2, g.ld32(record + 0x14u));
        g.stf(record + 0xCu, ctx->f[1]);
        if (g.ld32(record + 0x14u) != 0)
            g.st32(record + 0x14u, 0u);
        setReg(ctx, 2, g.ld32(record + 0x10u));
        setReg(ctx, 5, record);
        const uint32_t queue = g.ld32(self + 0x18u);
        setReg(ctx, 6, queue);
        if (g.ld32(record + 0x10u) != 0)
            virtualCall(queue, queue, 0x28u); // queue->virtual +0x28(record): re-sort
        else
        {
            virtualCall(queue, queue, 0x20u); // queue->virtual +0x20(record): push
            setReg(ctx, 2, 1u);
            g.st32(record + 0x10u, 1u);
        }
        ++i;
        setReg64(ctx, 19, i);
        setReg(ctx, 2, i < count ? 1u : 0u);
    }
    finish();
}
