// 0x1B9308 FormatAndSetText_1B9308(self): formats the two numbers +0x264 / +0x260 into self's text (+0x2B0,
// sprintfWide with the format 0x69CE50) and hands it to the label +0x29C (its virtual function at slot +0xC0 of the
// vtable at label+0x258, with (text, label)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9308, FormatAndSetText_1B9308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t text = self + 0x2B0u;
    setReg(ctx, 17, text);
    setReg(ctx, 4, text);
    setReg(ctx, 5, 0x69CE50u);
    setReg(ctx, 6, g.ld32(self + 0x264u));
    setReg(ctx, 7, g.ld32(self + 0x260u));
    call(rdram, ctx, runtime, 0x314E00u, {}); // sprintfWide(text, 0x69CE50, +0x264, +0x260)
    const uint32_t label = g.ld32(self + 0x29Cu);
    setReg(ctx, 6, label);
    setReg(ctx, 5, text);
    const uint32_t vtable = g.ld32(label + 0x258u);
    setReg(ctx, 2, vtable);
    const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xC0u));
    const uint32_t fn = g.ld32(vtable + 0xC4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, label + static_cast<uint32_t>(adjust));
    call(rdram, ctx, runtime, fn, {}); // label->virtual +0xC0(text, label)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
