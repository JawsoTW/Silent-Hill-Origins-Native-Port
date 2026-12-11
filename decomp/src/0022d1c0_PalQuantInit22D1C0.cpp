// 0x22D1C0 PalQuantInit22D1C0(pq) (RenderWare palette quantizer init): with depth = the word at gp-0x7C08, fills the
// 1 << depth doublewords at 0x702E70: entry i gets, for each set bit b of i (b below depth), bit 4 * (depth - 1 - b)
// (shift amounts taken mod 32, as sllv does; each value sign-extended as the game's 32-bit ORs are). Then creates
// the node free list (0x24C310 RwFreeListCreate(0x5C, 0x400, 4, hint 0x30411)) at pq+0x4004, takes the root node from
// it (RwFreeListAlloc) into pq+0x4000 and clears the root's children (0x22BD50(root + 0x1C)). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22D1C0, PalQuantInit22D1C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t pq = arg(ctx, 0);
    const uint32_t depth = g.ld32(reg(ctx, 28) - 0x7C08u);
    const auto sllv1 = [](uint32_t shift) {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(1u << (shift & 31u))));
    };
    const uint64_t count = sllv1(depth); // compared unsigned against the 64-bit index, as sltu does
    for (uint64_t i = 0; i < count; ++i)
    {
        uint64_t spread = 0;
        for (uint32_t bit = 0; depth != 0 && bit < depth; ++bit)
            if (i & sllv1(bit))
                spread |= sllv1((depth - (bit + 1)) << 2);
        g.st64(0x702E70u + static_cast<uint32_t>(i) * 8u, spread);
    }
    const uint32_t freeList = call(rdram, ctx, runtime, 0x24C310u, {0x5Cu, 0x400u, 4u, 0x30411u});
    g.st32(pq + 0x4004u, freeList);
    const uint32_t root = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {freeList, 0x30411u});
    g.st32(pq + 0x4000u, root);
    call(rdram, ctx, runtime, 0x22BD50u, {root + 0x1Cu});
    return ret(ctx, 1);
}
