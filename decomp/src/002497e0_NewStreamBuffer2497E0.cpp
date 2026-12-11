// 0x2497E0 NewStreamBuffer(size): a 0x1C-byte header (RwMalloc, hint 0x40409) and a buffer of size rounded up
// to 32 bytes, at least 0x400 before rounding and 0x80 after (0x2493A0). Header = {size, buffer, ?, 0, 0, 0,
// 1}; then 0x2496A0(header) must work. On any failure frees what it made (0x249400 for the buffer, RwFree for
// the header) and returns NULL; else returns the header.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2497E0, NewStreamBuffer2497E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t asked = reg64(ctx, 4);
    uint64_t size = asked > 0x3FF ? asked : 0x400;
    const uint32_t header = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                 {0x1C, 0x40409u});
    if (header == 0)
        return ret(ctx, 0);
    size = sx(static_cast<uint32_t>(size) + 0x1Fu) & ~uint64_t{0x1F};
    if (!(size > 0x7F))
        size = 0x80;
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2493A0u, {static_cast<uint32_t>(size)});
    if (buffer == 0) {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {header});
        return ret(ctx, 0);
    }
    g.st32(header, static_cast<uint32_t>(size));
    g.st32(header + 4u, buffer);
    g.st32(header + 0xCu, 0);
    g.st32(header + 0x10u, 0);
    g.st32(header + 0x14u, 0);
    g.st32(header + 0x18u, 1);
    if (call(rdram, ctx, runtime, 0x2496A0u, {header}) != 0)
        return ret(ctx, header);
    call(rdram, ctx, runtime, 0x249400u, {buffer});
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {header});
    return ret(ctx, 0);
}
