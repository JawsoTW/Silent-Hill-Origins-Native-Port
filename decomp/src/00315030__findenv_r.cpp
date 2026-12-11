// 0x315030 _findenv_r (reent, name, offset) (newlib): under the environment lock (0x31FDE0 / 0x31FDE8) looks name (up to any '=') up in
// environ (0x68752C): returns the value after "name=" with *offset = its index, else 0 (0 straight away, still locked, when
// environ is null)
#include "decomp_d.h"

PS2X_DECOMP(0x315030, _findenv_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t reent = arg(ctx, 0), name = arg(ctx, 1), offset = arg(ctx, 2);
    const uint32_t environAt = 0x68752Cu;
    jal(rdram, ctx, runtime, 0x31FDE0u);
    if (g.ld32(environAt) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t len = 0;
    for (uint32_t c = name; static_cast<int8_t>(g.ld8(c)) != 0 && g.ld8(c) != '='; ++c)
        ++len;
    for (uint32_t p = g.ld32(environAt); g.ld32(p) != 0; p += 4)
    {
        jal(rdram, ctx, runtime, 0x312DE0u, {g.ld32(p), name, len});
        if (reg64(ctx, 2) != 0)
            continue;
        const uint32_t value = g.ld32(p) + len;
        if (g.ld8(value) == '=')
        {
            g.st32(offset, static_cast<uint32_t>(static_cast<int32_t>(p - g.ld32(environAt)) >> 2));
            jal(rdram, ctx, runtime, 0x31FDE8u, {reent});
            ret(ctx, value + 1);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x31FDE8u, {reent});
    ret(ctx, 0);
}
