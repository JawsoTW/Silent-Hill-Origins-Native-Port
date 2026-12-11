// 0x258838 NewMeshArray(count): a header from the free list at gp-0x7A10 (RwFreeListAlloc, hint 0x30502) =
// {count, 0, entries}, entries = count * 0x14 bytes (RwMalloc, hint 0x1030502; none for count 0). Out of
// memory reports error {2, 0x24A120(0x80000013, bytes)} (giving the header back first) and returns NULL;
// a failed header reports bytes 0xC. Returns the header.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x258838, NewMeshArray258838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t count = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t error = stackFrame.at(0);
    const auto fail = [&](uint32_t bytes) {
        g.st32(error, 2);
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    const uint32_t header = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc),
                                 {g.ld32(gp - 0x7A10u), 0x30502u});
    if (header == 0)
        return fail(0xC);
    g.st32(header + 4u, 0);
    if (count == 0) {
        g.st32(header + 8u, 0);
        g.st32(header, 0);
        return ret(ctx, header);
    }
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(count)) * 0x14; // mult: lo/hi
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    const uint32_t entries = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                  {bytes, 0x1030502u});
    g.st32(header + 8u, entries);
    if (entries != 0) {
        g.st32(header, count);
        return ret(ctx, header);
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(gp - 0x7A10u), header});
    return fail(bytes);
}
