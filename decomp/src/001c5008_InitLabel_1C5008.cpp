// 0x1C5008 InitLabel_1C5008(label, cfg): 0x1B5448(label, cfg), clears +0x2D0/+0x2D4/+0x2D8, vtable +0x258 =
// 0x69EA28; reads the cfg's text 0x69EA18 into a cleared 0x80-byte buffer (0x197CB0(cfg, key, buf, 0x80)) and,
// when it is not empty, +0x2D4 = 0x197100(buf, -1). Returns label.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5008, InitLabel_1C5008, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t label = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xB0);
    g.st64(f.at(0x80u), reg64(ctx, 31)); // the prologue's saves (beyond the 0x40 bytes the calls see)
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
    }
    call(rdram, ctx, runtime, 0x1B5448u, {label, cfg});
    g.st32(label + 0x2D0u, 0);
    g.st32(label + 0x2D4u, 0);
    g.st32(label + 0x2D8u, 0);
    g.st32(label + 0x258u, 0x69EA28u);
    const uint32_t buf = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69EA18u, buf, 0x80u});
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(buf)))));
    if (g.ld8(buf) != 0)
        g.st32(label + 0x2D4u, call(rdram, ctx, runtime, 0x197100u, {buf, 0xFFFFFFFFu}));
    setReg(ctx, 4, buf);
    ret(ctx, label);
}
