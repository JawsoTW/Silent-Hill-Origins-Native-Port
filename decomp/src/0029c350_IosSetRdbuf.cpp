// 0x29C350 IosSetRdbuf(ios, sb) (C++ library): rdbuf(sb), sets _strbuf (+0) and the state (+0x1A) to badbit (4) when
// sb is null, else 0; returns the old streambuf.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C350, IosSetRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0), sb = arg(ctx, 1);
    const uint32_t state = (sb == 0 ? 1u : 0u) << 2;
    setReg(ctx, 3, state);
    const uint32_t old = g.ld32(ios);
    g.st32(ios, sb);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, old);
}
