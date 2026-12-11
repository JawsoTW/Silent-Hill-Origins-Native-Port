// 0x29D3D8 StreammarkerInit(marker, sb) (C++ library, streammarker::streammarker(streambuf*)): marker->sbuf (+4) =
// sb; leaves put mode first when sb is in it (flag 0x800, 0x29C708); marker->pos (+8) = gptr (+4) minus egptr (+8)
// when sb is in its backup area (flag 0x100) or eback (+0xC) otherwise; then links marker in front of sb's markers
// (+0x30). Returns the old first marker.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D3D8, StreammarkerInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t marker = arg(ctx, 0), sb = arg(ctx, 1);
    g.st32(marker + 4u, sb);
    uint32_t flags = g.ld32(sb);
    if ((flags & 0x800u) != 0)
    {
        call(rdram, ctx, runtime, 0x29C708u, {sb});
        flags = g.ld32(sb);
    }
    const uint32_t gptr = g.ld32(sb + 4u);
    const uint32_t base = (flags & 0x100u) != 0 ? g.ld32(sb + 8u) : g.ld32(sb + 0xCu);
    setReg(ctx, 3, base);
    g.st32(marker + 8u, gptr - base);
    const uint32_t first = g.ld32(sb + 0x30u);
    g.st32(marker, first);
    g.st32(sb + 0x30u, marker);
    ret(ctx, first);
}
