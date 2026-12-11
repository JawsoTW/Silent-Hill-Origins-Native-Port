// 0x1FEB08 ClearRef(ref): lets go of what a ref {+0 target, +6 count (16 bits)} points at. A ref to the empty
// target (0x701A70's) is left alone. With a count of 0 the ref is set to the empty target (SetWord) and that
// target's use count (+0x2C) and the ref's count go up. Otherwise the target's use count and the ref's count go
// down (the ref is cleared at 0); a target left unused (+0x2C = 0) and unowned (+0 = 0) is freed: its buffers
// (+0x14, +0x18) freed, unlinked from its list (+0x24 prev, +0x28 next), the ref set to the empty target as above,
// and the target given back (FreeTracked).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FEB08, ClearRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    constexpr uint32_t kEmpty = 0x701A70u;
    const Frame frame(ctx, 0x40);
    // points the ref at the empty target and counts the use; returns what the game leaves in v0
    const auto setEmpty = [&] {
        call(rdram, ctx, runtime, 0x1FEFE0u, {ref, g.ld32(kEmpty)}); // SetWord
        const uint32_t target = g.ld32(ref), empty = g.ld32(kEmpty);
        if (target == empty)
            return empty;
        const uint32_t uses = g.ld32(target + 0x2Cu) + 1u;
        g.st32(target + 0x2Cu, uses);
        g.st16(ref + 6u, static_cast<uint16_t>(g.ld16(ref + 6u) + 1u));
        return uses;
    };

    const uint32_t target = g.ld32(ref);
    if (target == g.ld32(kEmpty))
        return retVoid(ctx);
    if (static_cast<int16_t>(g.ld16(ref + 6u)) == 0)
        return ret(ctx, setEmpty());
    g.st32(target + 0x2Cu, g.ld32(target + 0x2Cu) - 1u);
    const uint16_t count = static_cast<uint16_t>(g.ld16(ref + 6u) - 1u);
    g.st16(ref + 6u, count);
    if (count == 0)
        g.st32(ref, 0);
    const uint32_t uses = g.ld32(target + 0x2Cu);
    if (uses != 0)
        return ret(ctx, uses);
    const uint32_t owner = g.ld32(target);
    if (owner != 0)
        return ret(ctx, owner);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(target + 0x14u)}); // OperatorDelete
    g.st32(target + 0x14u, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(target + 0x18u)});
    const uint32_t next = g.ld32(target + 0x28u), prev = g.ld32(target + 0x24u);
    g.st32(target + 0x18u, 0);
    if (next != 0)
        g.st32(next + 0x24u, prev);
    if (prev != 0)
        g.st32(prev + 0x28u, next);
    setEmpty();
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF700u, {target})), retVoid(ctx)); // FreeTracked
}
