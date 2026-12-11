// 0x294D28 GsSyncVField294D28(mode): the GS library's vsync-wait. g = 0x2945E0() (the library state at 0x67E770).
// If g->+8 is 0: 0x3217B0(mode) (wait for the vblank / DMA) and the field bit from GS CSR (bit 13); if it is set:
// 0x321840() (the field read back through the kernel), bit 13 of it. Returns that bit in interlace mode 1
// (g->+0 == 1), else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294D28, GsSyncVField294D28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {}); // a0 (the mode) goes on as it came
    setReg64(ctx, 16, reg64(ctx, 2));
    if (g.ld32(state + 8u) == 0)
    {
        call(rdram, ctx, runtime, 0x3217B0u, {});
        if (static_cast<int16_t>(g.ld16(state)) != 1)
            return finish(1);
        const uint64_t csr = g.ld64(0x12001000u);
        return finish(sext(static_cast<uint32_t>((csr >> 13) & 1u)));
    }
    call(rdram, ctx, runtime, 0x321840u, {});
    const uint64_t field = (static_cast<uint64_t>(static_cast<int64_t>(reg64(ctx, 2)) >> 13)) & 1u;
    setReg64(ctx, 4, field); // the game leaves the bit in a0
    if (static_cast<int16_t>(g.ld16(state)) != 1)
        return finish(1);
    return finish(field);
}
