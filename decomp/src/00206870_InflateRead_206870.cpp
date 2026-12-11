// 0x206870 InflateRead(st, len): reads len bytes of a compressed stream through zlib, 0x400 at a time, into a
// buffer on the stack (thrown away: a skip). The state keeps the file stream (+0), the bytes left in the file
// (+4), a 0x2000-byte input buffer (+8; position +0x2008, bytes held +0x200C), the z_stream (+0x2018) and the
// output limit (+0x2010) against total_out (+0x2030, 64-bit). With 0x1000 or more consumed, what is held moves to
// the front; with 0x1000 or more free, more is read (RwStreamRead 0x24D518). inflate 0x212848 runs until the chunk
// is full or the limit reached; Z_NEED_DICT, Z_DATA_ERROR and Z_MEM_ERROR give up on the chunk, anything else
// counts it in +0x2014. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206870, InflateRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zst = arg(ctx, 0);
    int32_t len = static_cast<int32_t>(arg(ctx, 1));
    const Frame frame(ctx, 0x450);
    const int saves[4][2] = {{17, 0x430}, {16, 0x440}, {18, 0x420}, {19, 0x410}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));

    const uint32_t zs = zst + 0x2018u; // z_stream: next_in, avail_in, ..., next_out +0x10, avail_out +0x14
    const auto belowLimit = [&]() {
        return g.ld64(zst + 0x2030u) < static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(zst + 0x2010u))));
    };
    while (len > 0)
    {
        const int32_t chunk = len < 0x401 ? len : 0x400;
        len -= chunk;
        g.st32(zst + 0x2028u, frame.at(0)); // next_out
        g.st32(zst + 0x202Cu, static_cast<uint32_t>(chunk)); // avail_out
        bool counted = true;
        if (belowLimit())
        {
            for (;;)
            {
                const int32_t pos = static_cast<int32_t>(g.ld32(zst + 0x2008u));
                if (pos >= 0x1000)
                {
                    const int32_t held = static_cast<int32_t>(g.ld32(zst + 0x200Cu));
                    if (held > 0)
                    {
                        for (int32_t k = 0; k < held; ++k) // what is held moves to the front
                            g.st8(zst + 8u + static_cast<uint32_t>(k), g.ld8(zst + 8u + static_cast<uint32_t>(pos + k)));
                        g.st32(zst + 0x2008u, 0u);
                    }
                    else if (held == 0)
                        g.st32(zst + 0x2008u, 0u);
                }
                else if (g.ld32(zst + 0x200Cu) == 0)
                    g.st32(zst + 0x2008u, 0u);

                const uint32_t used = g.ld32(zst + 0x200Cu) + g.ld32(zst + 0x2008u);
                int32_t space = static_cast<int32_t>(0x2000u - used);
                setReg(ctx, 6, static_cast<uint32_t>(space)); // still in a2 for inflate unless a read comes between
                if (space >= 0x1000)
                {
                    const int32_t left = static_cast<int32_t>(g.ld32(zst + 4u));
                    if (left < space)
                        space = left;
                    setReg(ctx, 6, static_cast<uint32_t>(space));
                    if (space > 0)
                    {
                        const uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(zst), zst + used + 8u, static_cast<uint32_t>(space)});
                        g.st32(zst + 0x200Cu, g.ld32(zst + 0x200Cu) + got);
                        g.st32(zst + 4u, g.ld32(zst + 4u) - got);
                    }
                }
                const uint32_t avail = g.ld32(zst + 0x200Cu);
                g.st32(zs + 4u, avail);
                g.st32(zs, zst + g.ld32(zst + 0x2008u) + 8u);
                const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x212848u, {zs, 0u})); // inflate(Z_NO_FLUSH)
                const uint32_t consumed = avail - g.ld32(zs + 4u);
                if (consumed != 0)
                {
                    g.st32(zst + 0x200Cu, g.ld32(zst + 0x200Cu) - consumed);
                    g.st32(zst + 0x2008u, g.ld32(zst + 0x2008u) + consumed);
                }
                if (r == -4 || r == -3 || r == 2) // Z_MEM_ERROR / Z_DATA_ERROR / Z_NEED_DICT
                {
                    counted = false;
                    break;
                }
                if (g.ld32(zst + 0x202Cu) == 0 || !belowLimit())
                    break;
            }
        }
        if (counted)
            g.st32(zst + 0x2014u, g.ld32(zst + 0x2014u) + static_cast<uint32_t>(chunk));
    }
    ret(ctx, 1u);
}
