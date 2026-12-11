// 0x1F55D8 LoadChunkIfValid(owner, header): a chunk header {+0 magic (4 bytes, compared with the string whose
// address is at 0x33EAFC, via 0x312364 = strncmp), +4 u16 version (must be 4), +6 u16 kind, +8 checksum,
// +0xC size, +0x10 data}. When the magic, version and 0x1D3380(data, size) checksum all match, the data goes to
// 0x1F46D8(owner, &data, kind) and 1 is returned; otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F55D8, LoadChunkIfValid, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), header = arg(ctx, 1);
    constexpr uint32_t kMagicPtr = 0x33EAFCu;
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t data = header + 0x10u;
    g.st32(frame.at(0x0), data);
    if (call(rdram, ctx, runtime, 0x312364u, {header, g.ld32(kMagicPtr), 4u}) != 0 ||
        g.ld16(header + 0x4u) != 4u ||
        call(rdram, ctx, runtime, 0x1D3380u, {data, g.ld32(header + 0xCu)}) != g.ld32(header + 0x8u))
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1F46D8u, {owner, frame.at(0x0), g.ld16(header + 0x6u)});
    ret(ctx, 1);
}
