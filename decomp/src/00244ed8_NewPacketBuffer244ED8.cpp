// 0x244ED8 NewPacketBuffer(width, height, data, depth, fromHeap): bytes = width * height * depth / 8. Room for
// ((bytes + 15) / 0x7FEE0 + 1) * 48 + 0xB0 bytes (0x1F6C28 = 64-bit unsigned divide) comes from RwMalloc (hint
// 0x30411) when fromHeap (low byte) is set, else from 0x22F778(size, 0) after 0x22E958(10). Then
// 0x244D28(buffer, data, bytes, fromHeap) builds it; returns that.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x244ED8, NewPacketBuffer244ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t area = static_cast<int64_t>(static_cast<int32_t>(reg(ctx, 4))) * static_cast<int32_t>(reg(ctx, 5));
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(area)) * static_cast<int32_t>(reg(ctx, 7));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t data = arg(ctx, 2);
    const uint32_t fromHeap = reg(ctx, 8) & 0xFFu;
    const uint64_t bytes = static_cast<uint32_t>(product) >> 3; // srl, then zero-extended
    const auto blocks = [&] {
        setReg64(ctx, 4, bytes + 0xF);
        setReg(ctx, 5, 0x7FEE0);
        call(rdram, ctx, runtime, 0x1F6C28u);
        const uint64_t q = reg64(ctx, 2) + 1;
        return static_cast<uint32_t>((q * 3) << 4) + 0xB0u;
    };
    uint32_t buffer;
    if (fromHeap != 0) {
        const uint32_t size = blocks();
        buffer = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {size, 0x30411u});
    } else {
        call(rdram, ctx, runtime, 0x22E958u, {10});
        const uint32_t size = blocks();
        buffer = call(rdram, ctx, runtime, 0x22F778u, {size, 0});
    }
    setReg64(ctx, 6, bytes);
    return (static_cast<void>(call(rdram, ctx, runtime, 0x244D28u, {buffer, data, static_cast<uint32_t>(bytes), fromHeap})), retVoid(ctx));
}
