// 0x273338 StreamWriteItems(buffer, size, count, stream): fread / fwrite style: the stream's write function (slot 0x34 of its table at
// +0x50)(stream, buffer, size * count), and returns the bytes done / size (items).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273338, StreamWriteItems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t size = reg64(ctx, 5);
    const uint32_t buffer = arg(ctx, 0), stream = arg(ctx, 3);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(size)) * static_cast<int32_t>(reg(ctx, 6));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t table = g.ld32(stream + 0x50u);
    const uint32_t fn = g.ld32(table + 0x34u);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, ctx->lo);
    setReg(ctx, 5, buffer);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, fn);
    const uint32_t done = reg(ctx, 2), divisor = static_cast<uint32_t>(size);
    if (divisor != 0) // divu: LO = quotient, HI = remainder (-1 / the dividend for 0, as the recompiler gives)
    {
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done / divisor)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done % divisor)));
    }
    else
    {
        ctx->lo = 0xFFFFFFFFFFFFFFFFull;
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(done)));
    }
    if (size == 0)
        runtime->handleBreak(rdram, ctx); // break 7: divide by zero
    setReg64(ctx, 2, ctx->lo);
    ctx->pc = reg(ctx, 31);
}
