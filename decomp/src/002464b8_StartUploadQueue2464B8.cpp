// 0x2464B8 StartUploadQueue(start, size): uploader state at 0x5C1180: +0x34 / +0x18 = start, +0x1C = size,
// gp-0x7AFC = 0. When the uploader is open (+0), allocates a queue of (entries at gp-0x7B00) * 12 bytes (RwMalloc,
// hint 0x40411; NULL = return 0) into +0x14, sets the queue fields (+4/+8/+0x2C/+0x30 = -1, +0xC/+0x10 = entries,
// +0x24 = 0) and the callback +0x20 = 0x245F78; when closed the callback is 0x245708. Then writes the fixed GS
// register packet at 0x704140 and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2464B8, StartUploadQueue2464B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t state = 0x5C1180u, gp = reg(ctx, 28);
    const uint32_t open = g.ld32(state);
    g.st32(state + 0x34u, arg(ctx, 0));
    g.st32(state + 0x1Cu, arg(ctx, 1));
    g.st32(state + 0x18u, arg(ctx, 0));
    g.st32(gp - 0x7AFCu, 0);
    if (open != 0) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(gp - 0x7B00u))) * 12; // mult
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        const uint32_t queue = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                    {static_cast<uint32_t>(product), 0x40411u});
        g.st32(state + 0x14u, queue);
        if (queue == 0)
            return ret(ctx, 0);
        const uint32_t entries = g.ld32(gp - 0x7B00u);
        g.st32(state + 0x30u, 0xFFFFFFFFu);
        g.st32(state + 0x10u, entries);
        g.st32(state + 0x20u, 0x245F78u);
        g.st32(state + 4u, 0xFFFFFFFFu);
        g.st32(state + 8u, 0xFFFFFFFFu);
        g.st32(state + 0xCu, entries);
        g.st32(state + 0x24u, 0);
        g.st32(state + 0x2Cu, 0xFFFFFFFFu);
    } else {
        g.st32(state + 0x20u, 0x245708u);
    }
    const uint32_t packet = 0x704140u;
    const uint64_t tag = (uint64_t{0x8000} << 45) | 0x8005u;
    WRITE128(packet + 0x20u, _mm_set_epi64x(0x53, 0));
    WRITE128(packet + 0x30u, _mm_set_epi64x(0xE, static_cast<int64_t>(tag)));
    WRITE128(packet + 0x00u, _mm_set_epi64x(0x3F, 0));
    WRITE128(packet + 0x10u, _mm_set_epi64x(0x51, 0));
    return ret(ctx, 1);
}
