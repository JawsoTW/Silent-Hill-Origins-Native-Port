// 0x254E60 CloseWorldModule254E60(x): for the two free lists in the engine-globals block at the offset in 0x6B3FA8:
// walks +4 with 0x24C840(list, 0x254300, 0) and +0 with 0x24C840(list, 0x254320, 0), destroys +0 then +4
// (0x24C418), decrements the counter at 0x6B3FAC and clears both words. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x254E60, CloseWorldModule254E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    auto block = [&]() { return g.ld32(0x6B3FA8u) + rw_engine::kGlobals; };
    setReg(ctx, 2, block());
    call(rdram, ctx, runtime, 0x24C840u, {g.ld32(block() + 4), 0x254300u, 0});
    setReg(ctx, 3, block());
    call(rdram, ctx, runtime, 0x24C840u, {g.ld32(block()), 0x254320u, 0});
    setReg(ctx, 3, block());
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(block())});
    setReg(ctx, 3, block());
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(block() + 4)});
    const uint32_t count = g.ld32(0x6B3FACu) - 1;
    const uint32_t b = block();
    g.st32(0x6B3FACu, count);
    g.st32(b + 4, 0);
    g.st32(b, 0);
    setReg(ctx, 4, count);
    setReg(ctx, 3, b);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
