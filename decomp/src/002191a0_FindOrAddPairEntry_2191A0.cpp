// 0x2191A0 FindOrAddPairEntry(owner, node, outKind, outIndex): gives a tree node its 8-byte entry in the owner's
// table (+0x30: count +0x28, entries +0x10). No node is kind 0, index 0. A kind-1 node is a sequence
// (FindOrAddSequence 0x219028). Otherwise the entry is {node+4's +0x14 id, then the +8 child's and the +0xC child's
// kinds (bytes +2 / +3) and indexes (+4 / +6)}, made by calling itself on both children (+0xC first). Two children
// with the same kind and index just pass them up; anything else is kind 0 and the index of the same entry in the
// table (from entry 1), else a new one at the end. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2191A0, FindOrAddPairEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1), outKind = arg(ctx, 2), outIndex = arg(ctx, 3);
    const Frame frame(ctx, 0x60);
    const int saves[4][2] = {{16, 0x50}, {17, 0x40}, {18, 0x30}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    if (node == 0)
    {
        g.st8(outKind, 0);
        g.st16(outIndex, 0);
        return retVoid(ctx); // v0 as it came in
    }
    if (g.ld32(node) == 1u)
    {
        call(rdram, ctx, runtime, 0x219028u, {owner, node, outKind, outIndex}); // FindOrAddSequence
        return retVoid(ctx); // v0 from it
    }
    // the entry being built, on the stack: id, kinds of the +8 / +0xC children, their indexes
    const uint32_t e = frame.at(0);
    const uint32_t info = g.ld32(node + 4u);
    g.st16(e, g.ld16(info + 0x14u));
    call(rdram, ctx, runtime, 0x2191A0u, {owner, g.ld32(node + 0xCu), e + 3u, e + 6u});
    call(rdram, ctx, runtime, 0x2191A0u, {owner, g.ld32(node + 8u), e + 2u, e + 4u});

    const uint8_t kindA = g.ld8(e + 2u), kindB = g.ld8(e + 3u);
    if (kindB == kindA && g.ld16(e + 6u) == g.ld16(e + 4u))
    {
        g.st8(outKind, kindA);
        g.st16(outIndex, g.ld16(e + 4u));
        return ret(ctx, g.ld16(e + 6u));
    }
    g.st8(outKind, 0);

    uint32_t table = g.ld32(owner + 0x30u);
    if (1 < static_cast<int32_t>(g.ld32(table + 0x28u)))
    {
        const uint32_t id = g.ld16(e), a = g.ld8(e + 2u), b = g.ld8(e + 3u), ia = g.ld16(e + 4u), ib = g.ld16(e + 6u);
        setReg(ctx, 8, id);
        setReg(ctx, 9, ia);
        setReg(ctx, 10, b);
        setReg(ctx, 11, ib);
        setReg(ctx, 7, a);
        for (uint32_t i = 1; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(table + 0x28u)); ++i)
        {
            const uint32_t at = g.ld32(table + 0x10u) + i * 8u;
            if (g.ld16(at) == id && g.ld16(at + 6u) == ib && g.ld8(at + 3u) == b && g.ld16(at + 4u) == ia &&
                g.ld8(at + 2u) == a)
            {
                g.st16(outIndex, static_cast<uint16_t>(i));
                return ret(ctx, a);
            }
            table = g.ld32(owner + 0x30u);
        }
    }
    table = g.ld32(owner + 0x30u);
    const uint32_t count = g.ld32(table + 0x28u);
    g.st32(table + 0x28u, count + 1u);
    const uint32_t slot = count * 8u + g.ld32(g.ld32(owner + 0x30u) + 0x10u);
    const uint64_t entry = g.ldu64(e);
    g.stu64(slot, entry); // sdl / sdr: any alignment
    g.st16(outIndex, static_cast<uint16_t>(count));
    setReg64(ctx, 2, entry);
    retVoid(ctx);
}
