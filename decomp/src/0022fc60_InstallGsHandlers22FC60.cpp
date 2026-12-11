// 0x22FC60 InstallGsHandlers22FC60(): the PS2 driver's interrupt setup. Keeps gp at 0x6B3F14 (for the handlers),
// adds 0x22DA28 as the VBLANK-start interrupt handler (AddIntcHandler(2, ..., 0), id at gp - 0x7BF0) and 0x22D460
// as the DMA handler of channels 1 (VIF1, id at gp - 0x7BEC) and 2 (GIF, gp - 0x7BE8). If one fails (-1) the ones
// added before it are removed, their ids become -1, and it returns 0. Else it marks the handlers on
// (gp - 0x7167), enables them (EnableIntc / EnableDmac answers at gp - 0x7BE4 / -0x7BE3 / -0x7BE2), sets VIF0_ERR
// bit 1 (and writes the same word to VIF1_ERR), clears D_CTRL bits 1 and 8-10, and returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22FC60, InstallGsHandlers22FC60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t vblankId = gp - 0x7BF0u, vif1Id = gp - 0x7BECu, gifId = gp - 0x7BE8u;
    const uint32_t kFailed = 0xFFFFFFFFu;
    const uint32_t kDmaHandler = 0x22D460u;
    g.st32(0x6B3F14u, gp);
    setReg64(ctx, 2, 0x6B3F14u); // v0 as the game leaves it (the kernel call's answer replaces it)

    const uint32_t vblank = call(rdram, ctx, runtime, 0x321000u, {2u, 0x22DA28u, 0u}); // AddIntcHandler
    setReg64(ctx, 17, sext(kFailed)); // s1
    g.st32(vblankId, vblank);
    if (vblank == kFailed)
        return finish(0);
    setReg64(ctx, 16, sext(kDmaHandler)); // s0
    setReg64(ctx, 2, 0x230000u); // v0 as the game leaves it (it builds the handler address there)
    const uint32_t vif1 = call(rdram, ctx, runtime, 0x321030u, {1u, kDmaHandler, 0u}); // AddDmacHandler
    g.st32(vif1Id, vif1);
    if (vif1 == kFailed)
    {
        call(rdram, ctx, runtime, 0x321020u, {2u, g.ld32(vblankId)}); // RemoveIntcHandler
        g.st32(vblankId, kFailed);
        return finish(0);
    }
    const uint32_t gif = call(rdram, ctx, runtime, 0x321030u, {2u, kDmaHandler, 0u});
    setReg64(ctx, 16, sext(gif));
    g.st32(gifId, gif);
    if (gif == kFailed)
    {
        call(rdram, ctx, runtime, 0x321050u, {1u, g.ld32(vif1Id)}); // RemoveDmacHandler
        const uint32_t id = g.ld32(vblankId);
        g.st32(vif1Id, kFailed);
        call(rdram, ctx, runtime, 0x321020u, {2u, id});
        g.st32(vblankId, kFailed);
        return finish(0);
    }
    g.st8(gp - 0x7167u, 1);
    g.st8(gp - 0x7BE4u, static_cast<uint8_t>(call(rdram, ctx, runtime, 0x321DC0u, {2u}))); // EnableIntc
    g.st8(gp - 0x7BE3u, static_cast<uint8_t>(call(rdram, ctx, runtime, 0x321E90u, {1u}))); // EnableDmac
    g.st8(gp - 0x7BE2u, static_cast<uint8_t>(call(rdram, ctx, runtime, 0x321E90u, {2u})));
    const uint32_t err = g.ld32(0x10003820u) | 2u; // VIF0_ERR
    g.st32(0x10003820u, err);
    g.st32(0x10003C20u, err); // VIF1_ERR
    g.st32(0x1000E000u, g.ld32(0x1000E000u) & 0xFFFFF8FDu); // D_CTRL
    finish(1);
}
