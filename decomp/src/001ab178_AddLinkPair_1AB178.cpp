// 0x1AB178 AddLinkPair_1AB178(obj, posA, idA, posB, idB): creates the link list 0x1AA390(0x1AA4A0(), 0, 0) into
// +0x160 and adds two nodes from 0x1AA770(0x1AA4A0(), 0): first idB (16 bits at +0x20) at posB, then idA at posA
// (12 bytes at +0x10), each with +0x22 = 0xFFFF, through the list's virtual add (table *(list +0x18), this offset
// +0x20, function +0x24) with (node, list). The function list runs this entry on into the next functions; only
// this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB178, AddLinkPair_1AB178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), posA = arg(ctx, 1), posB = arg(ctx, 3);
    const uint32_t idA = arg(ctx, 2) & 0xFFFFu, idB = arg(ctx, 4) & 0xFFFFu;
    Frame f(ctx, 0x70);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t offs[6] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {});
    g.st32(obj + 0x160u, call(rdram, ctx, runtime, 0x1AA390u, {pool, 0, 0}));
    auto add = [&](uint32_t id, uint32_t pos)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x1AA770u, {call(rdram, ctx, runtime, 0x1AA4A0u, {}), 0});
        g.st16(node + 0x20u, static_cast<uint16_t>(id));
        g.st64(node + 0x10u, g.ld64(pos));
        g.st32(node + 0x18u, g.ld32(pos + 8u));
        g.st16(node + 0x22u, 0xFFFFu);
        const uint32_t list = g.ld32(obj + 0x160u);
        const uint32_t table = g.ld32(list + 0x18u);
        const uint32_t self = list + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x20u))));
        call(rdram, ctx, runtime, g.ld32(table + 0x24u), {self, node, list});
    };
    add(idB, posB);
    add(idA, posA);
    retVoid(ctx);
}
