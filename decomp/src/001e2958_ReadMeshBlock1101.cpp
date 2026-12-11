// 0x1E2958 ReadMeshBlock1101(stream, chunk): reads into the chunk's buffer (+0x10) a 0x10-byte header, then the two
// parts whose sizes it gives (+4, +8) right after it (0x24D518(stream, dst, size) each). When the chunk's type word
// (first word of +0) is 0x1101 or 0x1102, fills the record at +0x14: +0 = 0, +4 = buffer, +8 = first part, +0xC =
// second part, +0x10 = 0x10 + both sizes. Returns chunk (whole register). 0x60-byte frame: return address at +0,
// s4..s0 at +0x10..+0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E2958, ReadMeshBlock1101, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), chunk64 = reg64(ctx, 5);
    const uint32_t chunk = static_cast<uint32_t>(chunk64);
    Frame f(ctx, 0x60);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], 80);
    g.st64(f.at(0x50), s[0]);
    g.st64(f.at(0x58), s[1]);
    g.st64(f.at(0x40), s[2]);
    g.st64(f.at(0x48), s[3]);
    g.st64(f.at(0x30), s[4]);
    g.st64(f.at(0x38), s[5]);
    g.st64(f.at(0x20), s[6]);
    g.st64(f.at(0x28), s[7]);
    g.st64(f.at(0x10), s[8]);
    g.st64(f.at(0x18), s[9]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 18, chunk64);
    const uint32_t buf = g.ld32(chunk + 0x10u);
    const uint32_t first = buf + 0x10u;
    setReg(ctx, 17, buf);
    setReg(ctx, 20, first);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x10u);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg(ctx, 6, g.ld32(buf + 4u));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, first);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint32_t size1 = g.ld32(buf + 4u);
    const uint32_t second = first + size1;
    setReg(ctx, 19, second);
    setReg(ctx, 16, size1 + 0x10u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 6, g.ld32(buf + 8u));
    setReg(ctx, 5, second);
    call(rdram, ctx, runtime, 0x24D518u);
    const uint32_t total = size1 + 0x10u + g.ld32(buf + 8u);
    // Fills the chunk's record (the order of the stores differs between the two types).
    const uint32_t type = g.ld32(g.ld32(chunk));
    if (type == 0x1101u)
    {
        const uint32_t rec = g.ld32(chunk + 0x14u);
        g.st32(rec, 0);
        g.st32(rec + 0x10u, total);
        g.st32(rec + 4u, buf);
        g.st32(rec + 0xCu, second);
        g.st32(rec + 8u, first);
    }
    if (g.ld32(g.ld32(chunk)) == 0x1102u)
    {
        const uint32_t rec = g.ld32(chunk + 0x14u);
        g.st32(rec + 0x10u, total);
        g.st32(rec + 4u, buf);
        g.st32(rec + 0xCu, second);
        g.st32(rec + 8u, first);
        g.st32(rec, 0);
    }
    setReg(ctx, 3, g.ld32(g.ld32(chunk)));
    setReg(ctx, 4, 0x1102u);
    setReg(ctx, 5, 0x1101u);
    std::memcpy(&ctx->r[16], s, 80);
    setReg64(ctx, 2, chunk64);
    retVoid(ctx);
}
