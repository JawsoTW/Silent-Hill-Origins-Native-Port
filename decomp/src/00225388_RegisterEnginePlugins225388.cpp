// 0x225388 RegisterEnginePlugins225388(): registers the engine's built-in plugins with 0x225798(size, id,
// constructor, destructor) in a fixed order (ids 0x40F, 0x401, 0x40D, 0x402 ... 0x409, 0x412, then 0x248AA0(),
// then 0x40A, 0x40B) and ORs all the results together. Returns 1 when that OR is not negative (every call gave
// an offset), else 0.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
struct Plugin
{
    uint32_t size, id, constructor, destructor;
};
const Plugin kFirst[] = {
    {0x8u, 0x40Fu, 0x24A008u, 0x24A048u},   {0x18u, 0x401u, 0x24ECC8u, 0x24ECA8u}, {0x0u, 0x40Du, 0x249FC8u, 0x249FE8u},
    {0x18u, 0x402u, 0x24B3F8u, 0x24B378u},  {0x4u, 0x403u, 0x225DE0u, 0x225E78u},  {0x4u, 0x404u, 0x24D108u, 0x24D190u},
    {0x4u, 0x405u, 0x224DD8u, 0x224D58u},   {0x220u, 0x406u, 0x226910u, 0x226AE0u}, {0x64u, 0x407u, 0x228888u, 0x228808u},
    {0x34u, 0x408u, 0x22B420u, 0x22B2D0u},  {0x60u, 0x409u, 0x248A40u, 0x248A78u}, {0x4u, 0x412u, 0x24EFB0u, 0x24F038u},
};
const Plugin kLast[] = {
    {0x84u, 0x40Au, 0x248980u, 0x248910u},
    {0x28u, 0x40Bu, 0x24CC58u, 0x24CCC0u},
};
}

PS2X_DECOMP(0x225388, RegisterEnginePlugins225388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    uint64_t all = 0;
    auto reg = [&](const Plugin &p)
    {
        call(rdram, ctx, runtime, 0x225798u, {p.size, p.id, p.constructor, p.destructor});
        all |= reg64(ctx, 2);
    };
    for (const Plugin &p : kFirst)
        reg(p);
    call(rdram, ctx, runtime, 0x248AA0u);
    all |= reg64(ctx, 2);
    for (const Plugin &p : kLast)
        reg(p);
    return ret(ctx, static_cast<int64_t>(all) > -1 ? 1 : 0);
}
