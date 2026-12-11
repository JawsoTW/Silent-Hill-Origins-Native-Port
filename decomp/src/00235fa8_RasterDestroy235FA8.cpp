// 0x235FA8 RasterDestroy235FA8(unused, raster) (the PS2 driver's raster destructor). The record is at
// raster + *(0x6B416C).
//   - A raster with a queue slot (record +0x17) gives it up (0x247148 ClaimQueueSlot(raster, 0)); then
//     0x246F40 ReleaseQueueSlot(raster).
//   - A sub-raster (+0x21 bit 7) owns nothing: return 1.
//   - Else it waits (0x22E120, twice a turn) while the GS still uses it (record +0 above 0), clears that count,
//     and frees (the memory hook at 0x730FC8 + 0x10C) its pixels (+0x24), the record's packet (+0x38) and its
//     seven level packets (+0x3C...), clearing each. If the count came back nonzero by then (a free that used the
//     raster again), it only clears those pointers. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x235FA8, RasterDestroy235FA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&]()
    {
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, 1);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t freeHook = 0x730FC8u + 0x10Cu;
    const uint32_t raster = reg(ctx, 5);
    setReg64(ctx, 17, reg64(ctx, 5)); // s1 (callees save it)
    if (g.ld8(raster + g.ld32(0x6B416Cu) + 0x17u) != 0)
    {
        call(rdram, ctx, runtime, 0x247148u, {raster, 0u});
    }
    call(rdram, ctx, runtime, 0x246F40u, {raster});
    if ((g.ld8(raster + 0x21u) & 0x80u) != 0)
        return finish();

    const uint32_t record = raster + g.ld32(0x6B416Cu);
    setReg64(ctx, 16, sext(record)); // s0
    while (static_cast<int32_t>(g.ld32(record)) > 0) // the GS still draws from it
    {
        call(rdram, ctx, runtime, 0x22E120u, {});
        call(rdram, ctx, runtime, 0x22E120u, {});
    }
    g.st32(record, 0);
    if (const uint32_t pixels = g.ld32(raster + 0x24u); pixels != 0)
        call(rdram, ctx, runtime, g.ld32(freeHook), {pixels});
    if (g.ld32(record) == 0)
    {
        if (const uint32_t packet = g.ld32(record + 0x38u); packet != 0)
        {
            call(rdram, ctx, runtime, g.ld32(freeHook), {packet});
            g.st32(record + 0x38u, 0);
        }
        setReg64(ctx, 18, sext(0x730FC8u)); // s2
        for (int32_t left = 6; left >= 0; --left) // the seven level packets
        {
            const uint32_t at = record + 0x3Cu + 4u * static_cast<uint32_t>(6 - left);
            setReg64(ctx, 16, sext(at));
            setReg64(ctx, 17, sext(static_cast<uint32_t>(left - 1)));
            if (const uint32_t packet = g.ld32(at); packet != 0)
            {
                call(rdram, ctx, runtime, g.ld32(freeHook), {packet});
                g.st32(at, 0);
            }
        }
    }
    else // the count came back: only forget the packets
    {
        if (g.ld32(record + 0x38u) != 0)
            g.st32(record + 0x38u, 0);
        for (uint32_t i = 0; i < 7; ++i)
            if (g.ld32(record + 0x3Cu + 4u * i) != 0)
                g.st32(record + 0x3Cu + 4u * i, 0);
    }
    finish();
}
