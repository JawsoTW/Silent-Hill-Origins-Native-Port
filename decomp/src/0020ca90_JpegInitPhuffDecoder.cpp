// 0x20CA90 JpegInitPhuffDecoder(cinfo): libjpeg's jinit_phuff_decoder (jdphuff.c): the 0x50-byte entropy decoder
// (alloc_small, pool 1) goes to cinfo+0x1BC with start_pass 0x20B978 and its four derived_tbls (+0x38..+0x44) cleared;
// then coef_bits (cinfo+0xA0) gets num_components (+0x24) * 64 ints (alloc_small), all -1. v0 is what the game
// leaves there: 0 after the fill, or the coef_bits pointer when there are no components.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20CA90, JpegInitPhuffDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    Frame frame(ctx, 0x20);
    // the game's frame: what its prologue saved, read back by its epilogue (a fill through a stray pointer can
    // overwrite it, and then the game returns with those values)
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x0), reg64(ctx, 31));
    const auto restore = [&]
    {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10)), 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x0)));
    };
    const uint32_t entropy = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x50u});
    g.st32(cinfo + 0x1BCu, entropy);
    g.st32(entropy + 0x0u, 0x20B978u);
    for (int i = 3; i >= 0; --i) // derived_tbls[i] = NULL, from the last one down
        g.st32(entropy + 0x38u + 4u * static_cast<uint32_t>(i), 0);
    const uint32_t coefBits =
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, g.ld32(cinfo + 0x24u) << 8});
    g.st32(cinfo + 0xA0u, coefBits);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
    {
        restore();
        ret(ctx, coefBits);
        return;
    }
    uint32_t out = coefBits;
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci)
        for (int i = 0; i < 64; ++i, out += 4u)
            g.st32(out, 0xFFFFFFFFu);
    restore();
    ret(ctx, 0);
}
