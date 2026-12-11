// 0x2479C8 PacketFlushVif2479C8() (puts VIF flushes in the DMA packet). Three times it opens a one-quad A+D GIF
// packet (0x247930(1)), adds the quad (0x3F, 0) (0x247998: register 0x3F, a no-op write), and calls the empty
// 0x247990. Between the rounds it makes room for one quad (0x22EF58(0, 1)) and puts a VIF quad at the packet pointer
// *(0x6B412C), moving it on by 0x10: first NOP / FLUSHE (0x10000000) / NOP / FLUSH (0x11000000), then NOP / FLUSHE /
// NOP / FLUSHA (0x13000000). The game builds them with ppacw from s0 = 0, s1 = 0x10000000 and the codes; only
// low words of zeroed registers reach the quads, so their upper halves (kept from the caller) never show.
// v0 is what the last 0x247998 left.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2479C8, PacketFlushVif2479C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    // the EE's ppacw rd, rs, rt: rd = {rt.w0, rt.w2, rs.w0, rs.w2}
    auto ppacw = [&](int rd, int rs, int rt)
    {
        uint32_t s[4], t[4];
        std::memcpy(s, &ctx->r[rs], 16);
        std::memcpy(t, &ctx->r[rt], 16);
        const uint32_t d[4] = {t[0], t[2], s[0], s[2]};
        std::memcpy(&ctx->r[rd], d, 16);
    };
    auto putVif = [&](int r) // the quad in register r at the packet pointer, which moves on
    {
        const uint32_t at = g.ld32(0x6B412Cu);
        std::memcpy(mem(rdram, at & ~15u), &ctx->r[r], 16); // port 5541: the packet is in the scratchpad
        setReg(ctx, 3, at + 0x10u);
        g.st32(0x6B412Cu, at + 0x10u);
    };
    auto openAD = [&]()
    {
        call(rdram, ctx, runtime, 0x247930u, {1});
        call(rdram, ctx, runtime, 0x247998u, {0x3F, 0});
    };

    openAD();
    setReg64(ctx, 16, 0); // s0 (low half; the upper half stays)
    call(rdram, ctx, runtime, 0x247990u);
    call(rdram, ctx, runtime, 0x22EF58u, {0, 1});
    setReg64(ctx, 4, 0x11000000u); // FLUSH
    setReg64(ctx, 17, 0x10000000u); // FLUSHE
    ppacw(4, 16, 4);
    ppacw(2, 16, 17);
    ppacw(4, 4, 2); // {FLUSHE, 0, FLUSH, 0}
    putVif(4);

    openAD();
    ppacw(17, 16, 17);
    call(rdram, ctx, runtime, 0x247990u);
    call(rdram, ctx, runtime, 0x22EF58u, {0, 1});
    setReg64(ctx, 3, 0x13000000u); // FLUSHA
    ppacw(16, 16, 3);
    ppacw(16, 16, 17); // {FLUSHE, 0, FLUSHA, 0}
    {
        const uint32_t at = g.ld32(0x6B412Cu);
        std::memcpy(mem(rdram, at & ~15u), &ctx->r[16], 16);
        setReg(ctx, 2, at + 0x10u);
        g.st32(0x6B412Cu, at + 0x10u);
    }

    openAD();
    call(rdram, ctx, runtime, 0x247990u);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
