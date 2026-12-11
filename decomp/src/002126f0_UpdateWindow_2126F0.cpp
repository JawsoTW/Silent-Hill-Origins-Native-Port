// 0x2126F0 UpdateWindow(strm, out): zlib inflate's updatewindow. The state (+0x24: {+0x2C wbits, +0x30 wsize, +0x34
// whave, +0x38 write, +0x3C window}) gets its window on first use (zalloc +0x28(opaque +0x30, 1 << wbits, 1); none
// returns 1) and the size set up on first use; the bytes written since the call (out - avail_out +0x14, ending at
// next_out +0x10) are copied in (MemCopy1D7F70): the last wsize of them filling the window, else into the ring at
// write, wrapping once. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2126F0, UpdateWindow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t strm = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);

    const uint32_t state = g.ld32(strm + 0x24u);
    if (g.ld32(state + 0x3Cu) == 0)
    {
        const uint32_t bits = g.ld32(state + 0x2Cu);
        setReg(ctx, 3, bits);
        const uint32_t window = call(rdram, ctx, runtime, g.ld32(strm + 0x28u), {g.ld32(strm + 0x30u), 1u << (bits & 31u), 1u});
        g.st32(state + 0x3Cu, window);
        if (window == 0)
        {
            ret(ctx, 1u);
            return;
        }
    }
    if (g.ld32(state + 0x30u) == 0)
    {
        g.st32(state + 0x38u, 0u);
        g.st32(state + 0x34u, 0u);
        g.st32(state + 0x30u, 1u << (g.ld32(state + 0x2Cu) & 31u));
    }

    const uint32_t size = g.ld32(state + 0x30u);
    uint32_t copy = out - g.ld32(strm + 0x14u);
    setReg(ctx, 7, size);
    if (copy >= size)
    {
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(state + 0x3Cu), g.ld32(strm + 0x10u) - size, size}); // MemCopy1D7F70
        g.st32(state + 0x38u, 0u);
        g.st32(state + 0x34u, g.ld32(state + 0x30u));
        ret(ctx, 0u);
        return;
    }
    const uint32_t write = g.ld32(state + 0x38u);
    uint32_t part = size - write;
    if (copy < part)
        part = copy;
    call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(state + 0x3Cu) + write, g.ld32(strm + 0x10u) - copy, part});
    copy -= part;
    if (copy != 0)
    {
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(state + 0x3Cu), g.ld32(strm + 0x10u) - copy, copy});
        g.st32(state + 0x38u, copy);
        g.st32(state + 0x34u, g.ld32(state + 0x30u));
        ret(ctx, 0u);
        return;
    }
    const uint32_t next = g.ld32(state + 0x38u) + part;
    g.st32(state + 0x38u, next);
    if (next == g.ld32(state + 0x30u))
        g.st32(state + 0x38u, 0u);
    const uint32_t have = g.ld32(state + 0x34u);
    if (have < g.ld32(state + 0x30u))
        g.st32(state + 0x34u, have + part);
    ret(ctx, 0u);
}
