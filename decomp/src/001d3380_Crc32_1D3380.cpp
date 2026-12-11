// 0x1D3380 Crc32_1D3380(data, length): the standard reflected CRC-32 of length bytes: builds the 256-entry table on
// the stack with 0x1D2B10(table), starts from 0xFFFFFFFF and returns the inverted result (0 for no bytes). The
// function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3380, Crc32_1D3380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t data = arg(ctx, 0);
    const uint32_t length = arg(ctx, 1);
    Frame f(ctx, 0x430);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x420u), q[0]);
        g.st64(f.at(0x428u), q[1]);
        g.st64(f.at(0x410u), q[2]);
        g.st64(f.at(0x418u), q[3]);
        g.st64(f.at(0x400u), reg64(ctx, 31));
    }
    const uint32_t table = f.at(0);
    call(rdram, ctx, runtime, 0x1D2B10u, {table});
    uint32_t crc = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < length; ++i)
    {
        const uint32_t index = (crc & 0xFFu) ^ g.ld8(data++);
        crc = (crc >> 8) ^ g.ld32(table + index * 4u);
    }
    ret(ctx, ~crc);
}
