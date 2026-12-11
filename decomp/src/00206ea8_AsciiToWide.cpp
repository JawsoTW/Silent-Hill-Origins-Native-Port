// 0x206EA8 AsciiToWide(text, buffer): copies a C string into 16-bit characters (each byte sign-extended), ending
// with a 0. Calls 0x312AE0(text) (strlen) first; without a buffer one of (length + 1) * 2 bytes comes from
// 0x202220. Returns the buffer (0 for no text).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206EA8, AsciiToWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    uint32_t text = arg(ctx, 0), buffer = arg(ctx, 1);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    Frame frame(ctx, 0x30);
    // the game's frame: what its prologue saved, read back by its epilogue (a copy into an overlapping or runaway
    // buffer can overwrite it, and then the game returns with those values)
    st<uint64_t>(rdram, frame.at(0x0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0
    const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {});
    if (buffer == 0)
        buffer = call(rdram, ctx, runtime, 0x202220u, {(length + 1u) << 1});
    uint32_t out = buffer;
    for (; g.ld8(text) != 0; ++text, out += 2u)
        g.st16(out, static_cast<uint16_t>(static_cast<int8_t>(g.ld8(text))));
    g.st16(out, 0);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x0)));
    ret(ctx, buffer);
}
