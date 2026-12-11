// 0x314098 StreamWrite (fp, buf, n): newlib __swrite: in append mode (__SAPP, 0x100) first seeks to the end (0x31F618(fp->_data, fp->_file, 0,
// 2)); clears __SOFF (0x1000) and returns 0x31F738(fp->_data (+0x54), fp->_file (+0xE), buf, n) (write)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x314098, StreamWrite, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    auto file = [&] { return static_cast<uint32_t>(static_cast<int16_t>(g.ld16(fp + 0xE))); };
    if (g.ld16(fp + 0xC) & 0x100)
        jal(rdram, ctx, runtime, 0x31F618u, {g.ld32(fp + 0x54), file(), 0u, 2u});
    g.st16(fp + 0xC, g.ld16(fp + 0xC) & 0xEFFFu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31F738u, {g.ld32(fp + 0x54), file(), buf, n})), retVoid(ctx));
}
