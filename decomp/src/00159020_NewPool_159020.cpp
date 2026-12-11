// 0x159020 NewPool_159020(owner, n): for 2 <= n <= 256: a zeroed block of n 0x50-byte entries (func_202220
// (0x202220)(n * 0x50), memset (0x3124F4)) and a 16-byte record {next, n, block, owner} (func_202160 (0x202160)(16))
// pushed in front of the list at the word 0x338620; returns the record (0 when n is out of range or the block
// could not be had)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x159020, NewPool_159020, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), n = reg64(ctx, 5);
    if (!(sext(static_cast<uint32_t>(n) - 2) < 0xFFu))
        return ret(ctx, 0);
    const uint32_t bytes = static_cast<uint32_t>(n) * 0x50u;
    call(rdram, ctx, runtime, 0x202220u, {bytes});
    const uint64_t block = reg64(ctx, 2);
    setReg(ctx, 5, 0);
    if (block == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, block);
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x3124F4u);
    call(rdram, ctx, runtime, 0x202160u, {0x10});
    const uint32_t record = reg(ctx, 2);
    g.st32(record + 0xC, static_cast<uint32_t>(owner));
    g.st32(record + 8, static_cast<uint32_t>(block));
    g.st32(record + 4, static_cast<uint32_t>(n));
    g.st32(record, g.ld32(0x338620u));
    g.st32(0x338620u, record);
    retVoid(ctx);
}
